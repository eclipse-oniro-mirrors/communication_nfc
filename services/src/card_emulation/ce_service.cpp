/*
 * Copyright (C) 2023-2023 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#include "ce_service.h"
#include "nfc_event_publisher.h"
#include "nfc_event_handler.h"
#include "external_deps_proxy.h"
#include "loghelper.h"
#include "nfc_sdk_common.h"
#include "setting_data_share_impl.h"
#include "accesstoken_kit.h"
#include "hap_token_info.h"

namespace OHOS {
namespace NFC {
const int FIELD_COMMON_EVENT_INTERVAL = 1000;
const int DEACTIVATE_TIMEOUT = 6000;
static const int DEFAULT_HOST_ROUTE_DEST = 0x00;
static const int PWR_STA_SWTCH_ON_SCRN_UNLCK = 0x01;
static const int PWR_STA_SWTCH_OFF = 0x02;
static const int PWR_STA_BATT_OFF = 0x04;
static const int PWR_STA_SWTCH_ON_SCRN_OFF = 0x08;
static const int PWR_STA_SWTCH_ON_SCRN_LOCK = 0x10;
static const int PWR_STA_SWTCH_ON_SCRN_OFF_LOCK = 0x20;
static const int DEFAULT_PWR_STA_HOST = PWR_STA_SWTCH_ON_SCRN_UNLCK;
static const int PWR_STA_HOST_ALL_SCREEN_STATE = PWR_STA_SWTCH_OFF | PWR_STA_SWTCH_ON_SCRN_OFF |
                                                 PWR_STA_SWTCH_ON_SCRN_OFF_LOCK;
static const int PWR_STA_HOST_ALL_UNLOCK_STATE = PWR_STA_SWTCH_OFF | PWR_STA_SWTCH_ON_SCRN_OFF_LOCK |
                                                 PWR_STA_SWTCH_ON_SCRN_LOCK;
static const int DEFAULT_PWR_STA_FOR_TECH_A_B = DEFAULT_PWR_STA_HOST | PWR_STA_SWTCH_OFF |
    PWR_STA_SWTCH_ON_SCRN_OFF | PWR_STA_SWTCH_ON_SCRN_LOCK | PWR_STA_SWTCH_ON_SCRN_OFF_LOCK;
constexpr const char* APP_REMOVED = "app_removed";
constexpr const char* APP_ADDED = "app_added";
const size_t MAX_AID_LENGTH = 128;
std::mutex g_defaultPaymentAppInitMutex = {};

CeService::CeService(std::weak_ptr<NfcService> nfcService, std::weak_ptr<NCI::INciCeInterface> nciCeProxy)
    : nfcService_(nfcService), nciCeProxy_(nciCeProxy)

{
    Uri nfcDefaultPaymentApp(KITS::NFC_DATA_URI_PAYMENT_DEFAULT_APP);
    ElementName defaultPaymentElement;
    DelayedSingleton<SettingDataShareImpl>::GetInstance()->GetElementName(
        nfcDefaultPaymentApp, KITS::DATA_SHARE_KEY_NFC_PAYMENT_DEFAULT_APP, defaultPaymentElement);
    {
        std::lock_guard<std::mutex> lock(configRoutingMutex_);
        defaultPaymentElement_ = defaultPaymentElement;
    }

    appStateObserver_ = std::make_shared<AppStateObserver>(this);
    DebugLog("CeService constructor end");
}

CeService::~CeService()
{
    hostCardEmulationManager_ = nullptr;
    aidToAidEntry_.clear();
    {
        std::lock_guard<std::mutex> lock(configRoutingMutex_);
        foregroundElement_.SetBundleName("");
        foregroundElement_.SetAbilityName("");
        foregroundElement_.SetDeviceID("");
        foregroundElement_.SetModuleName("");
        defaultPaymentElement_.SetBundleName("");
        defaultPaymentElement_.SetAbilityName("");
        defaultPaymentElement_.SetDeviceID("");
        defaultPaymentElement_.SetModuleName("");
    }
    initDefaultPaymentAppDone_ = false;
    dynamicAids_.clear();
    DebugLog("CeService deconstructor end");
}

CeService::ElementSnapshot CeService::GetElementSnapshot()
{
    ElementSnapshot snapshot;
    std::lock_guard<std::mutex> lock(configRoutingMutex_);
    snapshot.defaultElement = defaultPaymentElement_;
    snapshot.defaultInstalled = defaultPaymentBundleInstalled_;
    snapshot.foregroundElement = foregroundElement_;
    return snapshot;
}

void CeService::PublishFieldOnOrOffCommonEvent(bool isFieldOn)
{
    ExternalDepsProxy::GetInstance().PublishNfcFieldStateChanged(isFieldOn);
}

bool CeService::RegHceCmdCallback(const sptr<KITS::IHceCmdCallback> &callback, const std::string &type,
                                  Security::AccessToken::AccessTokenID callerToken)
{
    if (hostCardEmulationManager_ == nullptr) {
        ErrorLog("hce is null");
        return false;
    }
    return hostCardEmulationManager_->RegHceCmdCallback(callback, type, callerToken);
}

bool CeService::UnRegHceCmdCallback(const std::string &type, Security::AccessToken::AccessTokenID callerToken)
{
    if (hostCardEmulationManager_ == nullptr) {
        ErrorLog("hce is null");
        return false;
    }
    return hostCardEmulationManager_->UnRegHceCmdCallback(type, callerToken);
}

bool CeService::UnRegAllCallback(Security::AccessToken::AccessTokenID callerToken)
{
    if (hostCardEmulationManager_ == nullptr) {
        ErrorLog("hce is null");
        return false;
    }
    return hostCardEmulationManager_->UnRegAllCallback(callerToken);
}

bool CeService::IsDefaultService(const ElementName &element, const std::string &type)
{
    ElementSnapshot snapshot = GetElementSnapshot();
    return type == KITS::TYPE_PAYMENT && element.GetBundleName() == snapshot.defaultElement.GetBundleName() &&
           element.GetAbilityName() == snapshot.defaultElement.GetAbilityName();
}

bool CeService::SendHostApduData(const std::string &hexCmdData, bool raw, std::string &hexRespData,
                                 Security::AccessToken::AccessTokenID callerToken)
{
    if (hostCardEmulationManager_ == nullptr) {
        ErrorLog("hce is null");
        return false;
    }
    return hostCardEmulationManager_->SendHostApduData(hexCmdData, raw, hexRespData, callerToken);
}

bool CeService::InitConfigAidRouting(bool forceUpdate)
{
    DebugLog("AddAidRoutingHceAids: start, forceUpdate is %{public}d", forceUpdate);
    std::lock_guard<std::mutex> lock(configRoutingMutex_);
    std::map<std::string, AidEntry> aidEntries;
    BuildAidEntries(aidEntries);
    InfoLog("AddAidRoutingHceAids, aid entries cache size %{public}zu,aid entries newly builded size %{public}zu",
            aidToAidEntry_.size(), aidEntries.size());
    if (aidEntries == aidToAidEntry_ && !forceUpdate) {
        InfoLog("aid entries do not change.");
        return false;
    }

    auto nciCeProxyPtr = nciCeProxy_.lock();
    if (nciCeProxyPtr == nullptr) {
        ErrorLog("InitConfigAidRouting: nciCeProxy_ is nullptr.");
        return false;
    }
    nciCeProxyPtr->ClearAidTable();
    aidToAidEntry_.clear();
    bool addAllResult = true;
    for (const auto &pair : aidEntries) {
        AidEntry entry = pair.second;
        std::string aid = entry.aid;
        int aidInfo = entry.aidInfo;
        int power = entry.power;
        int route = entry.route;
        InfoLog("AddAidRoutingHceAids: aid= %{public}s, aidInfo= "
                "0x%{public}x, route=0x%{public}x, power=0x%{public}x",
                aid.c_str(), aidInfo, route, power);
        bool addResult = nciCeProxyPtr->AddAidRouting(aid, route, aidInfo, power);
        if (!addResult) {
            ErrorLog("AddAidRoutingHceAids: add aid failed aid= %{public}s", aid.c_str());
            addAllResult = false;
        }
    }
    if (addAllResult) {
        InfoLog("AddAidRoutingHceAids: add aids success, update the aid entries cache");
        aidToAidEntry_ = std::move(aidEntries);
    }
    DebugLog("AddAidRoutingHceAids: end");
    return true;
}

void CeService::HandleAppStateChanged(const std::string &bundleName, const std::string &abilityName,
                                      int abilityState)
{
    if (bundleName.empty()) {
        ErrorLog("OnForegroundApplicationChanged bundle name is empty.");
        return;
    }

    ElementSnapshot snapshot = GetElementSnapshot();
    if (bundleName != snapshot.foregroundElement.GetBundleName() ||
        abilityName != snapshot.foregroundElement.GetAbilityName()) {
        DebugLog("OnForegroundApplicationChanged not equal to the foreground element, no need to handle.");
        return;
    }
    if (abilityState == static_cast<int32_t>(AppExecFwk::ApplicationState::APP_STATE_FOREGROUND)) {
        DebugLog("OnForegroundApplicationChanged foreground state, no need to handle.");
        return;
    }

    ClearHceInfo();
    InfoLog("foreground app state change: refresh route table");
    ConfigRoutingAndCommit();
}

void CeService::BuildAidEntries(std::map<std::string, AidEntry> &aidEntries)
{
    std::vector<AppDataParser::HceAppAidInfo> hceApps;
    ExternalDepsProxy::GetInstance().GetHceApps(hceApps);
    InfoLog("AddAidRoutingHceOtherAids: hce apps size %{public}zu", hceApps.size());
    for (const AppDataParser::HceAppAidInfo &appAidInfo : hceApps) {
        bool isForeground = appAidInfo.element.GetBundleName() == foregroundElement_.GetBundleName() &&
                            appAidInfo.element.GetAbilityName() == foregroundElement_.GetAbilityName();
        bool isDefaultPayment = appAidInfo.element.GetBundleName() == defaultPaymentElement_.GetBundleName() &&
                                appAidInfo.element.GetAbilityName() == defaultPaymentElement_.GetAbilityName();
        for (const AppDataParser::AidInfo &aidInfo : appAidInfo.customDataAid) {
            // add payment aid of default payment app and foreground app
            // add other aid of all apps
            bool shouldAdd = KITS::KEY_OTHER_AID == aidInfo.name || isForeground || isDefaultPayment;
            if (!shouldAdd) {
                continue;
            }
            AidEntry aidEntry;
            aidEntry.aid = aidInfo.value;
            aidEntry.aidInfo = 0;
            aidEntry.power = DEFAULT_PWR_STA_FOR_TECH_A_B;
            if (appAidInfo.isOnHost) {
                aidEntry.power &= ~PWR_STA_SWTCH_OFF;
            } else if (appAidInfo.requiresUnlock) {
                aidEntry.power &= ~PWR_STA_SWTCH_ON_SCRN_LOCK;
            }
            if (appAidInfo.requiresScreenOn) {
                aidEntry.power &= ~PWR_STA_HOST_ALL_SCREEN_STATE;
            }
            if (appAidInfo.requiresUnlock) {
                aidEntry.power &= ~PWR_STA_HOST_ALL_UNLOCK_STATE;
            }
            aidEntry.route = DEFAULT_HOST_ROUTE_DEST;
            aidEntries[aidInfo.value] = aidEntry;
        }
    }
    for (const std::string &aid : dynamicAids_) {
        AidEntry aidEntry;
        aidEntry.aid = aid;
        aidEntry.aidInfo = 0;
        aidEntry.power = DEFAULT_PWR_STA_HOST;
        aidEntry.route = DEFAULT_HOST_ROUTE_DEST;
        aidEntries[aid] = aidEntry;
    }
}

void CeService::ClearAidEntriesCache()
{
    std::lock_guard<std::mutex> lock(configRoutingMutex_);
    aidToAidEntry_.clear();
    DebugLog("ClearAidEntriesCache end");
}

bool CeService::IsDynamicAid(const std::string &targetAid)
{
    for (const std::string &aid : dynamicAids_) {
        if (aid == targetAid) {
            return true;
        }
    }
    return false;
}

void CeService::OnDefaultPaymentServiceChange()
{
    ElementName newElement;
    Uri nfcDefaultPaymentApp(KITS::NFC_DATA_URI_PAYMENT_DEFAULT_APP);
    DelayedSingleton<SettingDataShareImpl>::GetInstance()->GetElementName(
        nfcDefaultPaymentApp, KITS::DATA_SHARE_KEY_NFC_PAYMENT_DEFAULT_APP, newElement);
    ElementSnapshot snapshot = GetElementSnapshot();
    if (newElement.GetURI() == snapshot.defaultElement.GetURI()) {
        InfoLog("OnDefaultPaymentServiceChange: payment service not change");
        return;
    }

    auto nfcServicePtr = nfcService_.lock();
    if (nfcServicePtr == nullptr) {
        ErrorLog("nfcService_ is nullptr.");
        return;
    }
    if (!nfcServicePtr->IsNfcEnabled()) {
        ErrorLog("NFC not enabled, should not happen.The default payment app is be set when nfc is enabled.");
        return;
    }
    nfcServicePtr->NotifyMessageToVendor(KITS::DEF_PAYMENT_APP_CHANGE_KEY, newElement.GetBundleName());
    ExternalDepsProxy::GetInstance().WriteDefaultPaymentAppChangeHiSysEvent(
        snapshot.defaultElement.GetBundleName(), newElement.GetBundleName());
    UpdateDefaultPaymentElement(newElement);
    InfoLog("OnDefaultPaymentServiceChange: refresh route table");
    ConfigRoutingAndCommit();
}
void CeService::OnAppAddOrChangeOrRemove(std::shared_ptr<EventFwk::CommonEventData> data)
{
    DebugLog("OnAppAddOrChangeOrRemove start");

    if (!AppEventCheckValid(data)) {
        return;
    }

    std::string action = data->GetWant().GetAction();
    ElementName element = data->GetWant().GetElement();
    std::string bundleName = element.GetBundleName();
    ElementSnapshot snapshot = GetElementSnapshot();

    InfoLog("OnAppAddOrChangeOrRemove: change bundleName %{public}s, default payment bundle name %{public}s, "
            "installed status %{public}d",
            bundleName.c_str(), snapshot.defaultElement.GetBundleName().c_str(),
            snapshot.defaultInstalled);

    auto nfcServicePtr = nfcService_.lock();
    if (nfcServicePtr == nullptr) {
        ErrorLog("nfcService_ is nullptr");
        return;
    }
    if (bundleName == snapshot.defaultElement.GetBundleName() &&
        action == EventFwk::CommonEventSupport::COMMON_EVENT_PACKAGE_REMOVED) {
        UpdateDefaultPaymentBundleInstalledStatus(false);
        ExternalDepsProxy::GetInstance().WriteDefaultPaymentAppChangeHiSysEvent(
            snapshot.defaultElement.GetBundleName(), APP_REMOVED);
        nfcServicePtr->NotifyMessageToVendor(KITS::DEF_PAYMENT_APP_REMOVED_KEY, bundleName);
    }

    if (bundleName == snapshot.defaultElement.GetBundleName() &&
        action == EventFwk::CommonEventSupport::COMMON_EVENT_PACKAGE_ADDED) {
        UpdateDefaultPaymentBundleInstalledStatus(true);
        ExternalDepsProxy::GetInstance().WriteDefaultPaymentAppChangeHiSysEvent(
            snapshot.defaultElement.GetBundleName(), APP_ADDED);
        nfcServicePtr->NotifyMessageToVendor(KITS::DEF_PAYMENT_APP_ADDED_KEY, bundleName);
    }

    if (!nfcServicePtr->IsNfcEnabled()) {
        ErrorLog(" NFC not enabled, not need to update routing entry ");
        return;
    }
    InfoLog("OnAppAddOrChangeOrRemove: refresh route table");
    ConfigRoutingAndCommit();
    DebugLog("OnAppAddOrChangeOrRemove end");
}

bool CeService::AppEventCheckValid(std::shared_ptr<EventFwk::CommonEventData> data)
{
    if (data == nullptr) {
        ErrorLog("invalid event data");
        return false;
    }
    std::string action = data->GetWant().GetAction();
    if (action.empty()) {
        ErrorLog("action is empty");
        return false;
    }
    if ((action != EventFwk::CommonEventSupport::COMMON_EVENT_PACKAGE_ADDED) &&
        (action != EventFwk::CommonEventSupport::COMMON_EVENT_PACKAGE_CHANGED) &&
        (action != EventFwk::CommonEventSupport::COMMON_EVENT_PACKAGE_REMOVED)) {
        InfoLog("not the interested action");
        return false;
    }

    ElementName element = data->GetWant().GetElement();
    std::string bundleName = element.GetBundleName();
    if (bundleName.empty()) {
        ErrorLog("invalid bundleName.");
        return false;
    }
    return true;
}
void CeService::UpdateDefaultPaymentBundleInstalledStatus(bool installed)
{
    InfoLog("UpdateDefaultPaymentBundleInstalledStatus: bundleName %{public}d", installed);
    std::lock_guard<std::mutex> lock(configRoutingMutex_);
    defaultPaymentBundleInstalled_ = installed;
}

void CeService::UpdateDefaultPaymentElement(const ElementName &element)
{
    InfoLog("UpdateDefaultPaymentElement: bundleName %{public}s", element.GetURI().c_str());
    std::lock_guard<std::mutex> lock(configRoutingMutex_);
    defaultPaymentElement_ = element;
    defaultPaymentBundleInstalled_ = true;
}
KITS::DefaultPaymentType CeService::GetDefaultPaymentType()
{
    ElementSnapshot snapshot = GetElementSnapshot();
    InfoLog("GetDefaultPaymentType: default payment bundle name %{public}s, "
            "installed status %{public}d",
            snapshot.defaultElement.GetBundleName().c_str(), snapshot.defaultInstalled);

    if (snapshot.defaultElement.GetBundleName().empty()) {
        return KITS::DefaultPaymentType::TYPE_EMPTY;
    }
    if (!snapshot.defaultInstalled) {
        return KITS::DefaultPaymentType::TYPE_UNINSTALLED;
    }
    auto nciCeProxyPtr = nciCeProxy_.lock();
    if (nciCeProxyPtr == nullptr) {
        ErrorLog("nciCeProxy is nullptr");
        return KITS::DefaultPaymentType::TYPE_UNINSTALLED;
    }
    if (snapshot.defaultElement.GetBundleName() == nciCeProxyPtr->GetSimVendorBundleName()) {
        return KITS::DefaultPaymentType::TYPE_UICC;
    }
    if (ExternalDepsProxy::GetInstance().IsHceApp(snapshot.defaultElement)) {
        return KITS::DefaultPaymentType::TYPE_HCE;
    }
    if (ExternalDepsProxy::GetInstance().IsOffhostAndSecureElementIsSIM(snapshot.defaultElement)) {
        return KITS::DefaultPaymentType::TYPE_UICC;
    }

    return KITS::DefaultPaymentType::TYPE_ESE;
}

void CeService::ConfigRoutingAndCommit()
{
    auto nfcServicePtr = nfcService_.lock();
    if (nfcServicePtr == nullptr) {
        ErrorLog("ConfigRoutingAndCommit: nfc service is null");
        return;
    }
    std::weak_ptr<NfcRoutingManager> routingManager = nfcServicePtr->GetNfcRoutingManager();
    auto routingManagerPtr = routingManager.lock();
    if (routingManagerPtr == nullptr) {
        ErrorLog("ConfigRoutingAndCommit: routing manager is null");
        return;
    }

    bool updateAids = false;
    bool updatePaymentType = UpdateDefaultPaymentType();
    if (updatePaymentType) {
        updateAids = InitConfigAidRouting(true);
    } else {
        updateAids = InitConfigAidRouting(false);
    }

    InfoLog(
        "ConfigRoutingAndCommit: aids updated status %{public}d, default payment type updated status %{public}d.",
        updateAids, updatePaymentType);
    if (updateAids || updatePaymentType) {
        routingManagerPtr->ComputeRoutingParams(defaultPaymentType_);
        routingManagerPtr->CommitRouting();
    }
}

void CeService::SearchElementByAid(const std::string &aid, ElementName &aidElement)
{
    if (aid.empty()) {
        InfoLog("aid is empty");
        return;
    }
    if (aid.size() > MAX_AID_LENGTH) {
        InfoLog("The length of aid is out of MAX_AID_LENGTH.aid.size is: %{public}lu", aid.size());
        return;
    }
    ElementSnapshot snapshot = GetElementSnapshot();
    // find dynamic aid
    if (IsDynamicAid(aid) && !snapshot.foregroundElement.GetBundleName().empty()) {
        InfoLog("is foreground element");
        aidElement.SetBundleName(snapshot.foregroundElement.GetBundleName());
        aidElement.SetAbilityName(snapshot.foregroundElement.GetAbilityName());
        return;
    }
    std::vector<AppDataParser::HceAppAidInfo> hceApps;
    ExternalDepsProxy::GetInstance().GetHceAppsByAid(aid, hceApps);
    if (hceApps.empty()) {
        InfoLog("No applications found");
        return;
    }
    // only one element, resolved
    if (hceApps.size() == 1) {
        ElementName element = hceApps[0].element;
        aidElement.SetBundleName(element.GetBundleName());
        aidElement.SetAbilityName(element.GetAbilityName());
        return;
    }
    InfoLog("Found too many applications");
    for (const AppDataParser::HceAppAidInfo &hceApp : hceApps) {
        ElementName elementName = hceApp.element;
        InfoLog("BundleName: %{public}s, AbilityName: %{public}s, appIndex: %{public}d",
                elementName.GetBundleName().c_str(), elementName.GetAbilityName().c_str(), hceApp.appIndex);

        bool isForeground = elementName.GetBundleName() == snapshot.foregroundElement.GetBundleName() &&
                           elementName.GetAbilityName() == snapshot.foregroundElement.GetAbilityName();
        bool isDefaultPayment = elementName.GetBundleName() == snapshot.defaultElement.GetBundleName() &&
                                elementName.GetAbilityName() == snapshot.defaultElement.GetAbilityName();
        if (isForeground) {
            // is foregroud, resolved
            InfoLog("is foreground element");
            aidElement.SetBundleName(elementName.GetBundleName());
            aidElement.SetAbilityName(elementName.GetAbilityName());
            return;
        } else if (isDefaultPayment && IsPaymentAid(aid, hceApp)) {
            // is default payment, resolved
            InfoLog("is default payment element");
            aidElement.SetBundleName(elementName.GetBundleName());
            aidElement.SetAbilityName(elementName.GetAbilityName());
            return;
        }
    }
    
    HandleOtherAidConflicted(hceApps);
    InfoLog("SearchElementByAid end.");
}
void CeService::HandleOtherAidConflicted(const std::vector<AppDataParser::HceAppAidInfo> &hceApps)
{
    InfoLog("too many applications found, let user decide.");
    TAG::NfcNotificationId notificationId = TAG::NFC_HCE_AID_CONFLICTED_ID;
    ExternalDepsProxy::GetInstance().PublishNfcNotification(notificationId, "", 0);
}

bool CeService::UpdateDefaultPaymentType()
{
    KITS::DefaultPaymentType defaultPaymentType = GetDefaultPaymentType();
    InfoLog("The last default payment type %{public}d, the new one %{public}d.", defaultPaymentType_,
            defaultPaymentType);
    if (defaultPaymentType == defaultPaymentType_) {
        return false;
    }
    std::lock_guard<std::mutex> lock(configRoutingMutex_);
    ExternalDepsProxy::GetInstance().WriteDefaultRouteChangeHiSysEvent(
        static_cast<int>(defaultPaymentType_), static_cast<int>(defaultPaymentType));
    defaultPaymentType_ = defaultPaymentType;
    NotifyDefaultPaymentType(static_cast<int>(defaultPaymentType_));
    return true;
}

bool CeService::IsPaymentAid(const std::string &aid, const AppDataParser::HceAppAidInfo &hceApp)
{
    for (const AppDataParser::AidInfo &aidInfo : hceApp.customDataAid) {
        if (KITS::KEY_PAYMENT_AID == aidInfo.name && aid == aidInfo.value) {
            return true;
        }
    }
    return false;
}

void CeService::HandleFieldActivated()
{
    auto nfcServicePtr = nfcService_.lock();
    if (nfcServicePtr == nullptr) {
        ErrorLog("nfcService is nullptr");
        return;
    }
    if (nfcServicePtr->eventHandler_ == nullptr) {
        return;
    }
    nfcServicePtr->eventHandler_->RemoveEvent(static_cast<uint32_t>(NfcCommonEvent::MSG_NOTIFY_FIELD_OFF));
    nfcServicePtr->eventHandler_->RemoveEvent(
        static_cast<uint32_t>(NfcCommonEvent::MSG_NOTIFY_FIELD_OFF_TIMEOUT));
    nfcServicePtr->eventHandler_->SendEvent(
        static_cast<uint32_t>(NfcCommonEvent::MSG_NOTIFY_FIELD_OFF_TIMEOUT), DEACTIVATE_TIMEOUT);

    uint64_t currentTime = KITS::NfcSdkCommon::GetRelativeTime();
    if (currentTime < lastFieldOnTime_) {
        WarnLog("currentTime = %{public}lu, lastFieldOnTime_ = %{public}lu", currentTime, lastFieldOnTime_);
        lastFieldOnTime_ = 0;
        return;
    }
    if (currentTime - lastFieldOnTime_ > FIELD_COMMON_EVENT_INTERVAL) {
        lastFieldOnTime_ = currentTime;
        nfcServicePtr->eventHandler_->SendEvent(static_cast<uint32_t>(NfcCommonEvent::MSG_NOTIFY_FIELD_ON));
    }
}

void CeService::HandleFieldDeactivated()
{
    auto nfcServicePtr = nfcService_.lock();
    if (nfcServicePtr == nullptr) {
        ErrorLog("nfcService is nullptr");
        return;
    }
    if (nfcServicePtr->eventHandler_ == nullptr) {
        return;
    }
    nfcServicePtr->eventHandler_->RemoveEvent(
        static_cast<uint32_t>(NfcCommonEvent::MSG_NOTIFY_FIELD_OFF_TIMEOUT));
    nfcServicePtr->eventHandler_->RemoveEvent(static_cast<uint32_t>(NfcCommonEvent::MSG_NOTIFY_FIELD_OFF));

    nfcServicePtr->eventHandler_->SendEvent(
        static_cast<uint32_t>(NfcCommonEvent::MSG_NOTIFY_FIELD_OFF), FIELD_COMMON_EVENT_INTERVAL);
}
void CeService::OnCardEmulationData(const std::vector<uint8_t> &data)
{
    if (hostCardEmulationManager_ == nullptr) {
        ErrorLog("hce is null");
        return;
    }
    hostCardEmulationManager_->OnHostCardEmulationDataNfcA(data);
}
void CeService::OnCardEmulationActivated()
{
    if (hostCardEmulationManager_ == nullptr) {
        ErrorLog("hce is null");
        return;
    }
    hostCardEmulationManager_->OnCardEmulationActivated();
}
void CeService::OnCardEmulationDeactivated()
{
    if (hostCardEmulationManager_ == nullptr) {
        ErrorLog("hce is null");
        return;
    }
    hostCardEmulationManager_->OnCardEmulationDeactivated();
}
OHOS::sptr<OHOS::IRemoteObject> CeService::AsObject()
{
    return nullptr;
}
void CeService::Initialize()
{
    DebugLog("CeService Initialize start");
    dataRdbObserver_ = sptr<DefaultPaymentServiceChangeCallback>(
        new (std::nothrow) DefaultPaymentServiceChangeCallback(shared_from_this()));
    InitDefaultPaymentApp();
    defaultPaymentType_ = GetDefaultPaymentType();
    ExternalDepsProxy::GetInstance().WriteDefaultRouteChangeHiSysEvent(
        static_cast<int>(KITS::DefaultPaymentType::TYPE_UNKNOWN), static_cast<int>(defaultPaymentType_));
    NotifyDefaultPaymentType(static_cast<int>(defaultPaymentType_));
    if (hostCardEmulationManager_ == nullptr) {
        InfoLog("CeService Initialize make_shared hostCardEmulationManager_");
        hostCardEmulationManager_ =
            std::make_shared<HostCardEmulationManager>(nfcService_, nciCeProxy_, shared_from_this());
    }
    auto nfcServicePtr = nfcService_.lock();
    if (nfcServicePtr != nullptr) {
        ElementSnapshot snapshot = GetElementSnapshot();
        nfcServicePtr->NotifyMessageToVendor(KITS::DEF_PAYMENT_APP_CHANGE_KEY,
            snapshot.defaultElement.GetBundleName());
    }
    DebugLog("CeService Initialize end");
}

bool CeService::InitDefaultPaymentApp()
{
    std::lock_guard<std::mutex> lock(g_defaultPaymentAppInitMutex);
    if (initDefaultPaymentAppDone_) {
        WarnLog("InitDefaultPaymentApp: already done");
        return false;
    }
    Uri nfcDefaultPaymentApp(KITS::NFC_DATA_URI_PAYMENT_DEFAULT_APP);
    if (dataRdbObserver_ == nullptr) {
        ErrorLog("dataRdbObserver_ is nullptr");
        return false;
    }
    KITS::ErrorCode registerResult = DelayedSingleton<SettingDataShareImpl>::GetInstance()->
        RegisterDataObserver(nfcDefaultPaymentApp, dataRdbObserver_);
    if (registerResult != KITS::ERR_NONE) {
        initDefaultPaymentAppDone_ = false;
        ErrorLog("register default payment app failed");
        return false;
    }
    ElementName defaultPaymentElement;
    DelayedSingleton<SettingDataShareImpl>::GetInstance()->GetElementName(
        nfcDefaultPaymentApp, KITS::DATA_SHARE_KEY_NFC_PAYMENT_DEFAULT_APP, defaultPaymentElement);
    bool installed = ExternalDepsProxy::GetInstance().IsBundleInstalled(defaultPaymentElement.GetBundleName());
    {
        std::lock_guard<std::mutex> lock(configRoutingMutex_);
        defaultPaymentElement_ = defaultPaymentElement;
        defaultPaymentBundleInstalled_ = installed;
    }

    std::string appStatus = installed ? APP_ADDED : APP_REMOVED;
    ExternalDepsProxy::GetInstance().WriteDefaultPaymentAppChangeHiSysEvent(
        defaultPaymentElement.GetBundleName(), appStatus);
    initDefaultPaymentAppDone_ = true;
    return true;
}

void CeService::Deinitialize()
{
    DebugLog("CeService Deinitialize start");
    ClearAidEntriesCache();
    {
        std::lock_guard<std::mutex> lock(configRoutingMutex_);
        foregroundElement_.SetBundleName("");
        foregroundElement_.SetAbilityName("");
        foregroundElement_.SetDeviceID("");
        foregroundElement_.SetModuleName("");
        defaultPaymentElement_.SetBundleName("");
        defaultPaymentElement_.SetAbilityName("");
        defaultPaymentElement_.SetDeviceID("");
        defaultPaymentElement_.SetModuleName("");
        dynamicAids_.clear();
    }
    initDefaultPaymentAppDone_ = false;
    Uri nfcDefaultPaymentApp(KITS::NFC_DATA_URI_PAYMENT_DEFAULT_APP);
    DelayedSingleton<SettingDataShareImpl>::GetInstance()->ReleaseDataObserver(nfcDefaultPaymentApp,
                                                                               dataRdbObserver_);
    DebugLog("CeService Deinitialize end");
}

bool CeService::StartHce(const ElementName &element, const std::vector<std::string> &aids)
{
    auto nfcServicePtr = nfcService_.lock();
    if (nfcServicePtr == nullptr) {
        ErrorLog("nfcService_ is nullptr.");
        return false;
    }
    if (!nfcServicePtr->IsNfcEnabled()) {
        ErrorLog("NFC not enabled, should not happen.");
        return false;
    }
    SetHceInfo(element, aids);
    InfoLog("StartHce: refresh route table");
    ConfigRoutingAndCommit();
    return true;
}

void CeService::SetHceInfo(const ElementName &element, const std::vector<std::string> &aids)
{
    InfoLog("SetHceInfo start.");
    std::lock_guard<std::mutex> lock(configRoutingMutex_);
    foregroundElement_ = element;
    ExternalDepsProxy::GetInstance().WriteForegroundAppChangeHiSysEvent(foregroundElement_.GetBundleName());
    dynamicAids_.clear();
    dynamicAids_ = std::move(aids);
}

void CeService::ClearHceInfo()
{
    InfoLog("ClearHceInfo start.");
    std::lock_guard<std::mutex> lock(configRoutingMutex_);
    foregroundElement_.SetBundleName("");
    foregroundElement_.SetAbilityName("");
    foregroundElement_.SetDeviceID("");
    foregroundElement_.SetModuleName("");
    ExternalDepsProxy::GetInstance().WriteForegroundAppChangeHiSysEvent(foregroundElement_.GetBundleName());
    dynamicAids_.clear();
}

bool CeService::StopHce(const ElementName &element, Security::AccessToken::AccessTokenID callerToken)
{
    ElementSnapshot snapshot = GetElementSnapshot();
    bool isForegroud = element.GetBundleName() == snapshot.foregroundElement.GetBundleName() &&
                       element.GetAbilityName() == snapshot.foregroundElement.GetAbilityName();
    if (isForegroud) {
        ClearHceInfo();
        InfoLog("StopHce: refresh route table");
        ConfigRoutingAndCommit();
    }
    if (hostCardEmulationManager_ == nullptr) {
        ErrorLog("hce is null"); // no need to unregister if hceManager is already null
        return true;
    }
    return hostCardEmulationManager_->UnRegAllCallback(callerToken);
}

bool CeService::HandleWhenRemoteDie(Security::AccessToken::AccessTokenID callerToken)
{
    Security::AccessToken::HapTokenInfo hapTokenInfo;
    int result = Security::AccessToken::AccessTokenKit::GetHapTokenInfo(callerToken, hapTokenInfo);

    InfoLog("get hap token info, result = %{public}d", result);
    if (result) {
        return false;
    }
    if (hapTokenInfo.bundleName.empty()) {
        ErrorLog("HandleWhenRemoteDie: not got bundle name");
        return false;
    }

    ElementSnapshot snapshot = GetElementSnapshot();
    bool isForegroud = hapTokenInfo.bundleName == snapshot.foregroundElement.GetBundleName();
    if (isForegroud) {
        ClearHceInfo();
        InfoLog("remote die: refresh route table");
        ConfigRoutingAndCommit();
    }
    if (hostCardEmulationManager_ == nullptr) {
        ErrorLog("hce is null"); // no need to unregister if hceManager is already null
        return true;
    }
    return hostCardEmulationManager_->UnRegAllCallback(callerToken);
}

void CeService::NotifyDefaultPaymentType(int paymentType)
{
    InfoLog("NotifyDefaultPaymentType: %{public}d", paymentType);
    auto nciCeProxyPtr = nciCeProxy_.lock();
    if (nciCeProxyPtr == nullptr) {
        ErrorLog("NotifyDefaultPaymentType: nciCeProxy_ is nullptr.");
        return;
    }
    nciCeProxyPtr->NotifyDefaultPaymentType(paymentType);
}

void CeService::HandleDataShareReady()
{
    // when bundle manager init done, when recv the event of dataShareReady;
    // app list and default payment app need to get from bundle manager, need init if not been initialized.
    InfoLog("HandleDataShareReady: Init app list and DefaultPayment App");
    ExternalDepsProxy::GetInstance().InitAppList();
    if (InitDefaultPaymentApp()) {
        ConfigRoutingAndCommit();
    }
}
} // namespace NFC
} // namespace OHOS