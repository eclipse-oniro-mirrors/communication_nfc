/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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
#define private public
#define protected public

#include <gtest/gtest.h>
#include <thread>

#include "nfc_service.h"
#include <unistd.h>
#include "app_data_parser.h"
#include "nfc_event_handler.h"
#include "nfc_controller.h"
#include "nfc_polling_params.h"
#include "nfc_sdk_common.h"
#include "nfc_watch_dog.h"
#include "want.h"
#include "nfc_preferences.h"
#include "tag_session.h"
#include "nci_native_selector.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class PollingTestForegroundCallback : public KITS::IForegroundCallback {
public:
    void OnTagDiscovered(KITS::TagInfoParcelable* tagInfo) override
    {
        (void)tagInfo;
    }

    OHOS::sptr<OHOS::IRemoteObject> AsObject() override
    {
        return nullptr;
    }
};

class PollingTestReaderModeCallback : public KITS::IReaderModeCallback {
public:
    void OnTagDiscovered(KITS::TagInfoParcelable* tagInfo) override
    {
        (void)tagInfo;
    }

    OHOS::sptr<OHOS::IRemoteObject> AsObject() override
    {
        return nullptr;
    }
};

class NfcPollingManagerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();

    std::shared_ptr<NfcService> nfcService_ {};
};

void NfcPollingManagerTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NfcPollingManagerTest." << std::endl;
}

void NfcPollingManagerTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NfcPollingManagerTest." << std::endl;
}

void NfcPollingManagerTest::SetUp()
{
    std::cout << " SetUp NfcPollingManagerTest." << std::endl;
}

void NfcPollingManagerTest::TearDown()
{
    std::cout << " TearDown NfcPollingManagerTest." << std::endl;
}

/**
 * @tc.name: IsForegroundEnabled001
 * @tc.desc: Test NfcPollingManager IsForegroundEnabled.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, IsForegroundEnabled001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    bool enable = nfcPollingManager.lock()->IsForegroundEnabled();
    ASSERT_TRUE(enable == false);
}
/**
 * @tc.name: DisableForegroundByDeathRcpt001
 * @tc.desc: Test NfcPollingManager DisableForegroundByDeathRcpt.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, DisableForegroundByDeathRcpt001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    bool disable = nfcPollingManager.lock()->DisableForegroundByDeathRcpt();
    ASSERT_TRUE(disable == true);
}
/**
 * @tc.name: DisableForegroundDispatch001
 * @tc.desc: Test NfcPollingManager DisableForegroundDispatch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, DisableForegroundDispatch001, TestSize.Level1)
{
    AppExecFwk::ElementName element;
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    bool disable = nfcPollingManager.lock()->DisableForegroundDispatch(element);
    ASSERT_TRUE(disable == true);
}
/**
 * @tc.name: DisableForegroundDispatch002
 * @tc.desc: Test NfcPollingManager DisableForegroundDispatch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, DisableForegroundDispatch002, TestSize.Level1)
{
    AppExecFwk::ElementName element;
    std::weak_ptr<NfcService> nfcService;
    std::weak_ptr<NCI::INciNfccInterface> nciNfccProxy;
    std::weak_ptr<NCI::INciTagInterface> nciTagProxy;
    std::shared_ptr<NFC::NfcPollingManager> nfcPollingManager =
        std::make_shared<NFC::NfcPollingManager>(nfcService, nciNfccProxy, nciTagProxy);
    bool disable = nfcPollingManager->DisableForegroundDispatch(element);
    ASSERT_TRUE(disable);
}
/**
 * @tc.name: EnableForegroundDispatch001
 * @tc.desc: Test NfcPollingManager EnableForegroundDispatch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, EnableForegroundDispatch001, TestSize.Level1)
{
    AppExecFwk::ElementName element;
    std::vector<uint32_t> discTech = {1, 2, 4, 5, 10};
    const sptr<KITS::IForegroundCallback> callback = nullptr;
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    bool enable = nfcPollingManager.lock()->EnableForegroundDispatch(element, discTech, callback);
    ASSERT_TRUE(enable == false);
}
/**
 * @tc.name: EnableForegroundDispatch002
 * @tc.desc: Test NfcPollingManager EnableForegroundDispatch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, EnableForegroundDispatch002, TestSize.Level1)
{
    AppExecFwk::ElementName element;
    std::vector<uint32_t> discTech = {1, 2, 4, 5, 10};
    const sptr<KITS::IForegroundCallback> callback = nullptr;
    std::weak_ptr<NfcService> nfcService;
    std::weak_ptr<NCI::INciNfccInterface> nciNfccProxy;
    std::weak_ptr<NCI::INciTagInterface> nciTagProxy;
    std::shared_ptr<NFC::NfcPollingManager> nfcPollingManager =
        std::make_shared<NFC::NfcPollingManager>(nfcService, nciNfccProxy, nciTagProxy);
    bool enable = nfcPollingManager->EnableForegroundDispatch(element, discTech, callback);
    ASSERT_TRUE(enable == false);
}
/**
 * @tc.name: EnableForegroundDispatch003
 * @tc.desc: Test NfcPollingManager EnableForegroundDispatch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, EnableForegroundDispatch003, TestSize.Level1)
{
    AppExecFwk::ElementName element;
    std::vector<uint32_t> discTech = {1, 2, 4, 5, 10};
    const sptr<KITS::IForegroundCallback> callback = nullptr;
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    std::weak_ptr<NCI::INciNfccInterface> nciNfccProxy;
    std::weak_ptr<NCI::INciTagInterface> nciTagProxy;
    std::shared_ptr<NFC::NfcPollingManager> nfcPollingManager =
        std::make_shared<NFC::NfcPollingManager>(nfcService, nciNfccProxy, nciTagProxy);
    bool enable = nfcPollingManager->EnableForegroundDispatch(element, discTech, callback);
    ASSERT_TRUE(enable == false);
}
/**
 * @tc.name: EnableForegroundDispatch004
 * @tc.desc: Test NfcPollingManager EnableForegroundDispatch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, EnableForegroundDispatch004, TestSize.Level1)
{
    AppExecFwk::ElementName element;
    std::vector<uint32_t> discTech = {1, 2, 4, 5, 10};
    const sptr<KITS::IForegroundCallback> callback = nullptr;
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    std::weak_ptr<NCI::INciNfccInterface> nciNfccProxy;
    std::weak_ptr<NCI::INciTagInterface> nciTagProxy;
    std::shared_ptr<NFC::NfcPollingManager> nfcPollingManager =
        std::make_shared<NFC::NfcPollingManager>(nfcService, nciNfccProxy, nciTagProxy);
    bool enable = nfcPollingManager->EnableForegroundDispatch(element, discTech, callback, true);
    ASSERT_TRUE(enable == false);
}
/**
 * @tc.name: GetForegroundData001
 * @tc.desc: Test NfcPollingManager GetForegroundData.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, GetForegroundData001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    std::shared_ptr<NfcPollingManager::ForegroundRegistryData> data = nfcPollingManager.lock()->GetForegroundData();
    ASSERT_TRUE(data != nullptr);
}

/**
 * @tc.name: GetPollingParameters001
 * @tc.desc: Test NfcPollingManager GetPollingParameters.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, GetPollingParameters001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    std::shared_ptr<NfcPollingParams> nfcPollingParams = nfcPollingManager.lock()->GetPollingParameters();
    ASSERT_TRUE(nfcPollingParams != nullptr);
}

/**
 * @tc.name: HandleScreenChanged001
 * @tc.desc: Test NfcPollingManager HandleScreenChanged.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, HandleScreenChanged001, TestSize.Level1)
{
    int screenState = 1;
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    nfcPollingManager.lock()->HandleScreenChanged(screenState);
    std::shared_ptr<NfcPollingParams> nfcPollingParams = nfcPollingManager.lock()->GetPollingParameters();
    ASSERT_TRUE(nfcPollingParams != nullptr);
}

/**
 * @tc.name: HandlePackageUpdated001
 * @tc.desc: Test NfcPollingManager HandlePackageUpdated.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, HandlePackageUpdated001, TestSize.Level1)
{
    std::shared_ptr<EventFwk::CommonEventData> data = std::make_shared<EventFwk::CommonEventData>();
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    nfcPollingManager.lock()->HandlePackageUpdated(data);
    std::shared_ptr<NfcPollingParams> nfcPollingParams = nfcPollingManager.lock()->GetPollingParameters();
    ASSERT_TRUE(nfcPollingParams != nullptr);
}

/**
 * @tc.name: HandlePackageUpdated002
 * @tc.desc: Test NfcPollingManager HandlePackageUpdated.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, HandlePackageUpdated002, TestSize.Level1)
{
    std::shared_ptr<EventFwk::CommonEventData> data = std::make_shared<EventFwk::CommonEventData>();
    AAFwk::Want want;
    want.SetAction(EventFwk::CommonEventSupport::COMMON_EVENT_PACKAGE_ADDED);
    data->SetWant(want);
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    bool res = nfcPollingManager.lock()->HandlePackageUpdated(data);
    ASSERT_TRUE(!res);
}

/**
 * @tc.name: HandlePackageUpdated003
 * @tc.desc: Test NfcPollingManager HandlePackageUpdated.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, HandlePackageUpdated003, TestSize.Level1)
{
    std::shared_ptr<EventFwk::CommonEventData> data = std::make_shared<EventFwk::CommonEventData>();
    AAFwk::Want want;
    want.SetAction(EventFwk::CommonEventSupport::COMMON_EVENT_PACKAGE_CHANGED);
    data->SetWant(want);
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    bool res = nfcPollingManager.lock()->HandlePackageUpdated(data);
    ASSERT_TRUE(!res);
}

/**
 * @tc.name: HandlePackageUpdated004
 * @tc.desc: Test NfcPollingManager HandlePackageUpdated.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, HandlePackageUpdated004, TestSize.Level1)
{
    std::shared_ptr<EventFwk::CommonEventData> data = std::make_shared<EventFwk::CommonEventData>();
    AAFwk::Want want;
    want.SetAction(EventFwk::CommonEventSupport::COMMON_EVENT_PACKAGE_REMOVED);
    data->SetWant(want);
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    bool res = nfcPollingManager.lock()->HandlePackageUpdated(data);
    ASSERT_TRUE(!res);
}

/**
 * @tc.name: HandlePackageUpdated005
 * @tc.desc: Test NfcPollingManager HandlePackageUpdated.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, HandlePackageUpdated005, TestSize.Level1)
{
    std::shared_ptr<EventFwk::CommonEventData> data = std::make_shared<EventFwk::CommonEventData>();
    AAFwk::Want want;
    want.SetAction(EventFwk::CommonEventSupport::COMMON_EVENT_USER_PRESENT);
    data->SetWant(want);
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    bool res = nfcPollingManager.lock()->HandlePackageUpdated(data);
    ASSERT_TRUE(!res);
}

/**
 * @tc.name: SendTagToForeground001
 * @tc.desc: Test NfcPollingManager SendTagToForeground.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, SendTagToForeground001, TestSize.Level1)
{
    KITS::TagInfoParcelable* tagInfo = nullptr;
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    nfcPollingManager.lock()->SendTagToForeground(tagInfo);
    ASSERT_TRUE(service != nullptr);
}

/**
 * @tc.name: EnableReaderMode001
 * @tc.desc: Test NfcPollingManager EnableReaderMode.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, EnableReaderMode001, TestSize.Level1)
{
    AppExecFwk::ElementName element;
    std::vector<uint32_t> discTech;
    sptr<KITS::IReaderModeCallback> callback = nullptr;
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    bool res = nfcPollingManager.lock()->EnableReaderMode(element, discTech, callback);
    ASSERT_TRUE(!res);
}
/**
 * @tc.name: EnableReaderMode002
 * @tc.desc: Test NfcPollingManager EnableReaderMode.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, EnableReaderMode002, TestSize.Level1)
{
    AppExecFwk::ElementName element;
    std::vector<uint32_t> discTech;
    sptr<KITS::IReaderModeCallback> callback = nullptr;
    std::weak_ptr<NfcService> nfcService;
    std::weak_ptr<NCI::INciNfccInterface> nciNfccProxy;
    std::weak_ptr<NCI::INciTagInterface> nciTagProxy;
    std::shared_ptr<NFC::NfcPollingManager> nfcPollingManager =
        std::make_shared<NFC::NfcPollingManager>(nfcService, nciNfccProxy, nciTagProxy);
    bool res = nfcPollingManager->EnableReaderMode(element, discTech, callback);
    ASSERT_TRUE(!res);
}
/**
 * @tc.name: EnableReaderMode003
 * @tc.desc: Test NfcPollingManager EnableReaderMode.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, EnableReaderMode003, TestSize.Level1)
{
    AppExecFwk::ElementName element;
    std::vector<uint32_t> discTech;
    sptr<KITS::IReaderModeCallback> callback = nullptr;
    std::weak_ptr<NfcService> nfcService;
    std::weak_ptr<NCI::INciNfccInterface> nciNfccProxy;
    std::shared_ptr<NCI::INciTagInterface> nciTagProxy = NCI::NciNativeSelector::GetInstance().GetNciTagInterface();
    std::shared_ptr<NFC::NfcPollingManager> nfcPollingManager =
        std::make_shared<NFC::NfcPollingManager>(nfcService, nciNfccProxy, nciTagProxy);
    bool res = nfcPollingManager->EnableReaderMode(element, discTech, callback);
    ASSERT_TRUE(!res);
}
/**
 * @tc.name: EnableReaderMode004
 * @tc.desc: Test NfcPollingManager EnableReaderMode.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, EnableReaderMode004, TestSize.Level1)
{
    AppExecFwk::ElementName element;
    std::vector<uint32_t> discTech;
    sptr<KITS::IReaderModeCallback> callback = nullptr;
    std::weak_ptr<NfcService> nfcService;
    std::weak_ptr<NCI::INciNfccInterface> nciNfccProxy;
    std::shared_ptr<NCI::INciTagInterface> nciTagProxy = NCI::NciNativeSelector::GetInstance().GetNciTagInterface();
    std::shared_ptr<NFC::NfcPollingManager> nfcPollingManager =
        std::make_shared<NFC::NfcPollingManager>(nfcService, nciNfccProxy, nciTagProxy);
    bool res = nfcPollingManager->EnableReaderMode(element, discTech, callback, true);
    ASSERT_TRUE(!res);
}

/**
 * @tc.name: GetReaderModeData001
 * @tc.desc: Test NfcPollingManager GetReaderModeData.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, GetReaderModeData001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    std::shared_ptr<NfcPollingManager::ReaderModeRegistryData> data = nfcPollingManager.lock()->GetReaderModeData();
    ASSERT_TRUE(data != nullptr);
}

/**
 * @tc.name: GetCurrentParameters001
 * @tc.desc: Test NfcPollingManager GetCurrentParameters.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, GetCurrentParameters001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    std::shared_ptr<NfcPollingManager::ReaderModeRegistryData> data = nfcPollingManager.lock()->GetReaderModeData();
    std::shared_ptr<NfcPollingParams> nfcCurrentParameters = nfcPollingManager.lock()->GetCurrentParameters();
    ASSERT_TRUE(nfcCurrentParameters != nullptr);
}

/**
 * @tc.name: DisableReaderModeByDeathRcpt001
 * @tc.desc: Test NfcPollingManager DisableReaderModeByDeathRcpt.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, DisableReaderModeByDeathRcpt001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    bool ret = nfcPollingManager.lock()->DisableReaderModeByDeathRcpt();
    ASSERT_TRUE(ret);
}

/**
 * @tc.name: IsReaderModeEnabled001
 * @tc.desc: Test NfcPollingManager IsReaderModeEnabled.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, IsReaderModeEnabled001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    bool ret = nfcPollingManager.lock()->IsReaderModeEnabled();
    ASSERT_TRUE(!ret);
}

/**
 * @tc.name: SendTagToReaderApp001
 * @tc.desc: Test NfcPollingManager SendTagToReaderApp.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, SendTagToReaderApp001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    KITS::TagInfoParcelable* tagInfo = nullptr;
    nfcPollingManager.lock()->SendTagToReaderApp(tagInfo);
    ASSERT_TRUE(service != nullptr);
}

/**
 * @tc.name: SendTagToReaderApp002
 * @tc.desc: Test NfcPollingManager SendTagToReaderApp.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, SendTagToReaderApp002, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    MessageParcel data;
    KITS::TagInfoParcelable* tagInfo = KITS::TagInfoParcelable::Unmarshalling(data);
    nfcPollingManager.lock()->SendTagToReaderApp(tagInfo);
    ASSERT_TRUE(service != nullptr);
}

/**
 * @tc.name: CheckForegroundApp001
 * @tc.desc: Test NfcPollingManager CheckForegroundApp.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, CheckForegroundApp001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    std::string readerBundle = "test";
    bool ret = nfcPollingManager.lock()->CheckForegroundApp(readerBundle);
    ASSERT_TRUE(!ret);
}

/**
 * @tc.name: CheckForegroundAbility001
 * @tc.desc: Test NfcPollingManager CheckForegroundAbility.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, CheckForegroundAbility001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    std::string readerBundle = "test";
    std::string readerAbility = "123";
    bool ret = nfcPollingManager.lock()->CheckForegroundAbility(readerBundle, readerAbility);
    ASSERT_TRUE(!ret);
}

/**
 * @tc.name: IsVendorInForeground001
 * @tc.desc: Test NfcPollingManager IsVendorInForeground.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, IsVendorInForeground001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    bool ret = nfcPollingManager.lock()->IsVendorInForeground();
    ASSERT_TRUE(!ret);
}

/**
 * @tc.name: StartPollingLoop001
 * @tc.desc: Test NfcPollingManager StartPollingLoop with empty nfc service.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, StartPollingLoop001, TestSize.Level1)
{
    std::weak_ptr<NfcService> emptyService;
    std::weak_ptr<NCI::INciNfccInterface> nciNfccProxy;
    std::weak_ptr<NCI::INciTagInterface> nciTagProxy;
    std::shared_ptr<NFC::NfcPollingManager> nfcPollingManager =
        std::make_shared<NFC::NfcPollingManager>(emptyService, nciNfccProxy, nciTagProxy);
    nfcPollingManager->StartPollingLoop(true);
    ASSERT_TRUE(nfcPollingManager != nullptr);
}

/**
 * @tc.name: StartPollingLoop002
 * @tc.desc: Test NfcPollingManager StartPollingLoop when nfc disabled.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, StartPollingLoop002, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    nfcPollingManager.lock()->StartPollingLoop(true);
    ASSERT_TRUE(nfcPollingManager.lock() != nullptr);
}

/**
 * @tc.name: StartPollingLoop003
 * @tc.desc: Test NfcPollingManager StartPollingLoop with nfc enabled and force update.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, StartPollingLoop003, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    service->nfcState_ = KITS::STATE_ON;
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    nfcPollingManager.lock()->StartPollingLoop(true);
    ASSERT_TRUE(nfcPollingManager.lock() != nullptr);
    service->nfcState_ = KITS::STATE_OFF;
}

/**
 * @tc.name: StartPollingLoop004
 * @tc.desc: Test NfcPollingManager StartPollingLoop without force skips update.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, StartPollingLoop004, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    service->nfcState_ = KITS::STATE_ON;
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    nfcPollingManager.lock()->StartPollingLoop(false);
    nfcPollingManager.lock()->StartPollingLoop(false);
    ASSERT_TRUE(nfcPollingManager.lock() != nullptr);
    service->nfcState_ = KITS::STATE_OFF;
}

/**
 * @tc.name: HandleScreenChanged002
 * @tc.desc: Test NfcPollingManager HandleScreenChanged with empty nci proxies.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, HandleScreenChanged002, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NCI::INciNfccInterface> nciNfccProxy;
    std::weak_ptr<NCI::INciTagInterface> nciTagProxy;
    std::shared_ptr<NFC::NfcPollingManager> nfcPollingManager =
        std::make_shared<NFC::NfcPollingManager>(service, nciNfccProxy, nciTagProxy);
    nfcPollingManager->HandleScreenChanged(1);
    ASSERT_TRUE(nfcPollingManager != nullptr);
}

/**
 * @tc.name: HandlePackageUpdated006
 * @tc.desc: Test NfcPollingManager HandlePackageUpdated with nullptr data.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, HandlePackageUpdated006, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    bool ret = nfcPollingManager.lock()->HandlePackageUpdated(nullptr);
    ASSERT_TRUE(ret == false);
}

/**
 * @tc.name: EnableForegroundDispatch005
 * @tc.desc: Test NfcPollingManager EnableForegroundDispatch with invalid callback.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, EnableForegroundDispatch005, TestSize.Level1)
{
    AppExecFwk::ElementName element;
    std::vector<uint32_t> discTech = {1, 2};
    const sptr<KITS::IForegroundCallback> callback = nullptr;
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    service->nfcState_ = KITS::STATE_ON;
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    bool enable = nfcPollingManager.lock()->EnableForegroundDispatch(element, discTech, callback);
    ASSERT_TRUE(enable == false);
    service->nfcState_ = KITS::STATE_OFF;
}

/**
 * @tc.name: EnableForegroundDispatch006
 * @tc.desc: Test NfcPollingManager EnableForegroundDispatch with empty tech list.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, EnableForegroundDispatch006, TestSize.Level1)
{
    AppExecFwk::ElementName element;
    std::vector<uint32_t> discTech;
    sptr<KITS::IForegroundCallback> callback = new PollingTestForegroundCallback();
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    service->nfcState_ = KITS::STATE_ON;
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    bool enable = nfcPollingManager.lock()->EnableForegroundDispatch(element, discTech, callback);
    ASSERT_TRUE(enable == true);
    ASSERT_TRUE(nfcPollingManager.lock()->GetForegroundData()->isEnabled_ == false);
    service->nfcState_ = KITS::STATE_OFF;
}

/**
 * @tc.name: EnableForegroundDispatch007
 * @tc.desc: Test NfcPollingManager EnableForegroundDispatch registers foreground data.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, EnableForegroundDispatch007, TestSize.Level1)
{
    AppExecFwk::ElementName element;
    std::vector<uint32_t> discTech = {1, 2};
    sptr<KITS::IForegroundCallback> callback = new PollingTestForegroundCallback();
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    service->nfcState_ = KITS::STATE_ON;
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    bool enable = nfcPollingManager.lock()->EnableForegroundDispatch(element, discTech, callback);
    ASSERT_TRUE(enable == true);
    ASSERT_TRUE(nfcPollingManager.lock()->GetForegroundData()->isEnabled_ == true);
    nfcPollingManager.lock()->GetForegroundData()->isEnabled_ = false;
    service->nfcState_ = KITS::STATE_OFF;
}

/**
 * @tc.name: DisableForegroundDispatch003
 * @tc.desc: Test NfcPollingManager DisableForegroundDispatch with nfc enabled.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, DisableForegroundDispatch003, TestSize.Level1)
{
    AppExecFwk::ElementName element;
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    service->nfcState_ = KITS::STATE_ON;
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    bool disable = nfcPollingManager.lock()->DisableForegroundDispatch(element);
    ASSERT_TRUE(disable == true);
    service->nfcState_ = KITS::STATE_OFF;
}

/**
 * @tc.name: EnableReaderMode005
 * @tc.desc: Test NfcPollingManager EnableReaderMode with invalid callback.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, EnableReaderMode005, TestSize.Level1)
{
    AppExecFwk::ElementName element;
    std::vector<uint32_t> discTech = {1, 2};
    const sptr<KITS::IReaderModeCallback> callback = nullptr;
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    service->nfcState_ = KITS::STATE_ON;
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    bool enable = nfcPollingManager.lock()->EnableReaderMode(element, discTech, callback);
    ASSERT_TRUE(enable == false);
    service->nfcState_ = KITS::STATE_OFF;
}

/**
 * @tc.name: EnableReaderMode006
 * @tc.desc: Test NfcPollingManager EnableReaderMode with empty tech list.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, EnableReaderMode006, TestSize.Level1)
{
    AppExecFwk::ElementName element;
    std::vector<uint32_t> discTech;
    sptr<KITS::IReaderModeCallback> callback = new PollingTestReaderModeCallback();
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    service->nfcState_ = KITS::STATE_ON;
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    bool enable = nfcPollingManager.lock()->EnableReaderMode(element, discTech, callback);
    ASSERT_TRUE(enable == true);
    ASSERT_TRUE(nfcPollingManager.lock()->GetReaderModeData()->isEnabled_ == false);
    service->nfcState_ = KITS::STATE_OFF;
}

/**
 * @tc.name: EnableReaderMode007
 * @tc.desc: Test NfcPollingManager EnableReaderMode registers reader mode data.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, EnableReaderMode007, TestSize.Level1)
{
    AppExecFwk::ElementName element;
    std::vector<uint32_t> discTech = {1, 2};
    sptr<KITS::IReaderModeCallback> callback = new PollingTestReaderModeCallback();
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    service->nfcState_ = KITS::STATE_ON;
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    bool enable = nfcPollingManager.lock()->EnableReaderMode(element, discTech, callback);
    ASSERT_TRUE(enable == true);
    ASSERT_TRUE(nfcPollingManager.lock()->GetReaderModeData()->isEnabled_ == true);
    nfcPollingManager.lock()->GetReaderModeData()->isEnabled_ = false;
    service->nfcState_ = KITS::STATE_OFF;
}

/**
 * @tc.name: DisableReaderMode001
 * @tc.desc: Test NfcPollingManager DisableReaderMode with empty service.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, DisableReaderMode001, TestSize.Level1)
{
    AppExecFwk::ElementName element;
    std::weak_ptr<NfcService> emptyService;
    std::weak_ptr<NCI::INciNfccInterface> nciNfccProxy;
    std::weak_ptr<NCI::INciTagInterface> nciTagProxy;
    std::shared_ptr<NFC::NfcPollingManager> nfcPollingManager =
        std::make_shared<NFC::NfcPollingManager>(emptyService, nciNfccProxy, nciTagProxy);
    bool disable = nfcPollingManager->DisableReaderMode(element);
    ASSERT_TRUE(disable == true);
}

/**
 * @tc.name: DisableReaderMode002
 * @tc.desc: Test NfcPollingManager DisableReaderMode with nfc enabled.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, DisableReaderMode002, TestSize.Level1)
{
    AppExecFwk::ElementName element;
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    service->nfcState_ = KITS::STATE_ON;
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    bool disable = nfcPollingManager.lock()->DisableReaderMode(element);
    ASSERT_TRUE(disable == true);
    ASSERT_TRUE(nfcPollingManager.lock()->GetReaderModeData()->isEnabled_ == false);
    service->nfcState_ = KITS::STATE_OFF;
}

/**
 * @tc.name: IsForegroundEnabled002
 * @tc.desc: Test NfcPollingManager IsForegroundEnabled without foreground app.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, IsForegroundEnabled002, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    bool savedEnabled = nfcPollingManager.lock()->GetForegroundData()->isEnabled_;
    nfcPollingManager.lock()->GetForegroundData()->isEnabled_ = true;
    bool enable = nfcPollingManager.lock()->IsForegroundEnabled();
    ASSERT_TRUE(enable == false);
    nfcPollingManager.lock()->GetForegroundData()->isEnabled_ = savedEnabled;
}

/**
 * @tc.name: IsReaderModeEnabled002
 * @tc.desc: Test NfcPollingManager IsReaderModeEnabled without foreground app.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, IsReaderModeEnabled002, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    bool savedEnabled = nfcPollingManager.lock()->GetReaderModeData()->isEnabled_;
    nfcPollingManager.lock()->GetReaderModeData()->isEnabled_ = true;
    bool enable = nfcPollingManager.lock()->IsReaderModeEnabled();
    ASSERT_TRUE(enable == false);
    nfcPollingManager.lock()->GetReaderModeData()->isEnabled_ = savedEnabled;
}

/**
 * @tc.name: SendTagToForeground002
 * @tc.desc: Test NfcPollingManager SendTagToForeground without registered callback.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, SendTagToForeground002, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    std::vector<int> techList = {1};
    std::vector<AppExecFwk::PacMap> extras;
    std::string tagUid = "01020304";
    KITS::TagInfoParcelable tagInfo(techList, extras, tagUid, 1, nullptr);
    nfcPollingManager.lock()->SendTagToForeground(&tagInfo);
    ASSERT_TRUE(service != nullptr);
}

/**
 * @tc.name: SendTagToReaderApp003
 * @tc.desc: Test NfcPollingManager SendTagToReaderApp without registered callback.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, SendTagToReaderApp003, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NFC::NfcPollingManager> nfcPollingManager = service->GetNfcPollingManager();
    std::vector<int> techList = {1};
    std::vector<AppExecFwk::PacMap> extras;
    std::string tagUid = "01020304";
    KITS::TagInfoParcelable tagInfo(techList, extras, tagUid, 1, nullptr);
    nfcPollingManager.lock()->SendTagToReaderApp(&tagInfo);
    ASSERT_TRUE(service != nullptr);
}

/**
 * @tc.name: IsVendorInForeground002
 * @tc.desc: Test NfcPollingManager IsVendorInForeground with empty tag proxy.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPollingManagerTest, IsVendorInForeground002, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr<NCI::INciNfccInterface> nciNfccProxy;
    std::weak_ptr<NCI::INciTagInterface> nciTagProxy;
    std::shared_ptr<NFC::NfcPollingManager> nfcPollingManager =
        std::make_shared<NFC::NfcPollingManager>(service, nciNfccProxy, nciTagProxy);
    bool ret = nfcPollingManager->IsVendorInForeground();
    ASSERT_TRUE(ret == false);
}
}
}
}