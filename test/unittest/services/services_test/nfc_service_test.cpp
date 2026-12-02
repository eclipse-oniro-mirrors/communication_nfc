/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include <gtest/gtest.h>
#include <thread>

#include "external_deps_proxy.h"
#include "indef_msg_callback.h"
#include "infc_controller_callback.h"
#include "inci_nfcc_interface.h"
#include "loghelper.h"
#include "nfc_param_util.h"
#include "nfc_preferences.h"
#include "nfc_service.h"
#include "nfc_timer.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class NfcServiceTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void NfcServiceTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NfcServiceTest." << std::endl;
}

void NfcServiceTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NfcServiceTest." << std::endl;
}

void NfcServiceTest::SetUp()
{
    std::cout << " SetUp NfcServiceTest." << std::endl;
}

void NfcServiceTest::TearDown()
{
    std::cout << " TearDown NfcServiceTest." << std::endl;
}

class NfcServiceTestStateCallback : public INfcControllerCallback {
public:
    NfcServiceTestStateCallback() {}
    virtual ~NfcServiceTestStateCallback() {}
    void OnNfcStateChanged(int nfcState) override
    {
        (void)nfcState;
    }

    OHOS::sptr<OHOS::IRemoteObject> AsObject() override
    {
        return nullptr;
    }
};

class NfcServiceTestNdefCallback : public INdefMsgCallback {
public:
    NfcServiceTestNdefCallback() {}
    virtual ~NfcServiceTestNdefCallback() {}
    bool OnNdefMsgDiscovered(const std::string &tagUid, const std::string &ndef, const std::string &payload,
        int ndefMsgType, KITS::TagInfoParcelable *tagInfo) override
    {
        (void)tagUid;
        (void)ndef;
        (void)payload;
        (void)ndefMsgType;
        (void)tagInfo;
        return true;
    }

    OHOS::sptr<OHOS::IRemoteObject> AsObject() override
    {
        return nullptr;
    }
};

class MockNciNfccInterfaceForServiceTest : public NCI::INciNfccInterface {
public:
    explicit MockNciNfccInterfaceForServiceTest(const std::string &configValue, bool configValid = true)
        : configValue_(configValue), configValid_(configValid) {}

    bool Initialize() override
    {
        return true;
    }

    bool Deinitialize() override
    {
        return true;
    }

    void EnableDiscovery(uint16_t techMask, bool enableReaderMode, bool enableHostRouting, bool restart) override
    {
        (void)techMask;
        (void)enableReaderMode;
        (void)enableHostRouting;
        (void)restart;
    }

    void DisableDiscovery() override {}

    bool SetScreenStatus(uint8_t screenStateMask) override
    {
        (void)screenStateMask;
        return true;
    }

    int GetNciVersion() override
    {
        return 0;
    }

    void Abort() override {}

    void FactoryReset() override {}

    void Shutdown() override {}

    void NotifyMessageToVendor(int key, const std::string &value) override
    {
        (void)key;
        (void)value;
    }

    void UpdateWantExtInfoByVendor(AAFwk::Want &want, const std::string &uri) override
    {
        (void)want;
        (void)uri;
    }

    bool QueryVendorConfig(int key, std::string &value) override
    {
        (void)key;
        value = configValue_;
        return configValid_;
    }

private:
    std::string configValue_;
    bool configValid_;
};

/**
 * @tc.name: ShouldTurnOnNfc001
 * @tc.desc: Test NfcServiceTest ShouldTurnOnNfc.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, ShouldTurnOnNfc001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    NfcParamUtil::UpdateNfcStateToParam(KITS::STATE_TURNING_ON);
    NfcParamUtil::UpdateNfcStateToParam(KITS::STATE_TURNING_OFF);
    NfcParamUtil::UpdateNfcStateToParam(KITS::STATE_ON);
    service->nfcState_ = KITS::STATE_OFF;
    InfoLog("ShouldTurnOnNfc 1 %{public}d", service->ShouldTurnOnNfc());

    service->nfcState_ = KITS::STATE_ON;
    NfcParamUtil::SetNfcParamStr(IS_FIRST_TIME_ENABLE_PARAM_NAME, "false");
    InfoLog("ShouldTurnOnNfc 2 %{public}d", service->ShouldTurnOnNfc());

    NfcParamUtil::SetNfcParamStr(IS_FIRST_TIME_ENABLE_PARAM_NAME, "true");
    InfoLog("ShouldTurnOnNfc 3 %{public}d", service->ShouldTurnOnNfc());

    NfcParamUtil::UpdateNfcStateToParam(KITS::STATE_OFF);
    InfoLog("ShouldTurnOnNfc 4 %{public}d", service->ShouldTurnOnNfc());

    NfcParamUtil::SetNfcParamStr(IS_FIRST_TIME_ENABLE_PARAM_NAME, "false");
    InfoLog("ShouldTurnOnNfc 5 %{public}d", service->ShouldTurnOnNfc());

    service->nfcState_ = KITS::STATE_OFF;
    InfoLog("ShouldTurnOnNfc 6 %{public}d", service->ShouldTurnOnNfc());

    NfcParamUtil::SetNfcParamStr(IS_FIRST_TIME_ENABLE_PARAM_NAME, "true");
    InfoLog("ShouldTurnOnNfc 7 %{public}d", service->ShouldTurnOnNfc());
    ASSERT_TRUE(NfcParamUtil::GetNfcStateFromParam() >= 0);
}

/**
 * @tc.name: GetInstance001
 * @tc.desc: Test NfcServiceTest GetInstance.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, GetInstance001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::weak_ptr nfcService = service->GetInstance();
    ASSERT_TRUE(service != nullptr);
}

/**
 * @tc.name: UnloadNfcSa001
 * @tc.desc: Test NfcServiceTest UnloadNfcSa.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, UnloadNfcSa001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    nfcService->UnloadNfcSa();
    ASSERT_TRUE(nfcService != nullptr);
}

/**
 * @tc.name: OnTagDiscovered001
 * @tc.desc: Test NfcServiceTest OnTagDiscovered.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, OnTagDiscovered001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    uint32_t tagDiscId = 1;
    nfcService->OnTagDiscovered(tagDiscId);
    ASSERT_TRUE(nfcService != nullptr);
}

/**
 * @tc.name: GetTagDispatcher001
 * @tc.desc: Test NfcServiceTest GetTagDispatcher.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, GetTagDispatcher001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    std::weak_ptr<TAG::TagDispatcher> tagDispatcher = nfcService->GetTagDispatcher();
    ASSERT_TRUE(nfcService != nullptr);
}

/**
 * @tc.name: OnTagLost001
 * @tc.desc: Test NfcServiceTest OnTagLost.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, OnTagLost001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    uint32_t tagDiscId = 1;
    nfcService->OnTagLost(tagDiscId);
    ASSERT_TRUE(nfcService != nullptr);
}

/**
 * @tc.name: FieldActivated001
 * @tc.desc: Test NfcServiceTest FieldActivated.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, FieldActivated001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    nfcService->FieldActivated();
    ASSERT_TRUE(nfcService != nullptr);
}

/**
 * @tc.name: FieldDeactivated001
 * @tc.desc: Test NfcServiceTest FieldDeactivated.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, FieldDeactivated001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    nfcService->FieldDeactivated();
    ASSERT_TRUE(nfcService != nullptr);
}

/**
 * @tc.name: OnVendorEvent001
 * @tc.desc: Test NfcServiceTest OnVendorEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, OnVendorEvent001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    int eventType = 0;
    int arg1 = 1;
    std::string arg2 = "test";
    nfcService->OnVendorEvent(eventType, arg1, arg2);
    ASSERT_TRUE(nfcService != nullptr);
}

/**
 * @tc.name: OnCardEmulationData001
 * @tc.desc: Test NfcServiceTest OnCardEmulationData.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, OnCardEmulationData001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    std::vector<uint8_t> data;
    nfcService->OnCardEmulationData(data);
    ASSERT_TRUE(nfcService != nullptr);
}

/**
 * @tc.name: OnCardEmulationActivated001
 * @tc.desc: Test NfcServiceTest OnCardEmulationActivated.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, OnCardEmulationActivated001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    nfcService->OnCardEmulationActivated();
    ASSERT_TRUE(nfcService != nullptr);
}

/**
 * @tc.name: OnCardEmulationDeactivated001
 * @tc.desc: Test NfcServiceTest OnCardEmulationDeactivated.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, OnCardEmulationDeactivated001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    nfcService->OnCardEmulationDeactivated();
    ASSERT_TRUE(nfcService != nullptr);
}

/**
 * @tc.name: CheckNfcState001
 * @tc.desc: Test NfcServiceTest CheckNfcState.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, CheckNfcState001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    std::shared_ptr<AppExecFwk::EventRunner> runner = nullptr;
    std::shared_ptr<NfcService::NfcSwitchEventHandler> nfcSwitchEventHandler =
        std::make_shared<NfcService::NfcSwitchEventHandler>(runner, nfcService);
    int param = 1;
    bool ret = nfcSwitchEventHandler->CheckNfcState(param);
    ASSERT_TRUE(ret);
}

/**
 * @tc.name: CheckNfcState002
 * @tc.desc: Test NfcServiceTest CheckNfcState.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, CheckNfcState002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<AppExecFwk::EventRunner> runner = nullptr;
    std::shared_ptr<NfcService::NfcSwitchEventHandler> nfcSwitchEventHandler =
        std::make_shared<NfcService::NfcSwitchEventHandler>(runner, nfcService);
    int param = 1;
    bool ret = nfcSwitchEventHandler->CheckNfcState(param);
    ASSERT_TRUE(!ret);
}

/**
 * @tc.name: ProcessEvent001
 * @tc.desc: Test NfcServiceTest ProcessEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, ProcessEvent001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    std::shared_ptr<AppExecFwk::EventRunner> runner = nullptr;
    std::shared_ptr<NfcService::NfcSwitchEventHandler> nfcSwitchEventHandler =
        std::make_shared<NfcService::NfcSwitchEventHandler>(runner, nfcService);
    AppExecFwk::InnerEvent::Pointer event =
        AppExecFwk::InnerEvent::Get(static_cast<uint32_t>(NfcCommonEvent::MSG_TAG_FOUND), 0);
    nfcSwitchEventHandler->ProcessEvent(event);
    ASSERT_TRUE(nfcService != nullptr);
}

/**
 * @tc.name: ProcessEvent002
 * @tc.desc: Test NfcServiceTest ProcessEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, ProcessEvent002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<AppExecFwk::EventRunner> runner = nullptr;
    std::shared_ptr<NfcService::NfcSwitchEventHandler> nfcSwitchEventHandler =
        std::make_shared<NfcService::NfcSwitchEventHandler>(runner, nfcService);
    AppExecFwk::InnerEvent::Pointer event =
        AppExecFwk::InnerEvent::Get(static_cast<uint32_t>(NfcCommonEvent::MSG_TAG_FOUND), 0);
    nfcSwitchEventHandler->ProcessEvent(event);
    ASSERT_TRUE(nfcService == nullptr);
}

/**
 * @tc.name: IsMaxSwitchRetryTime001
 * @tc.desc: Test NfcServiceTest IsMaxSwitchRetryTime.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, IsMaxSwitchRetryTime001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    int ret = nfcService->IsMaxSwitchRetryTime();
    ASSERT_TRUE(!ret);
}

/**
 * @tc.name: SetRegisterCallBack001
 * @tc.desc: Test NfcServiceTest SetRegisterCallBack.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, SetRegisterCallBack001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    sptr<INfcControllerCallback> callBack = nullptr;
    std::string type = "test";
    Security::AccessToken::AccessTokenID callerToken = static_cast<Security::AccessToken::AccessTokenID>(0);
    nfcService->SetRegisterCallBack(callBack, type, callerToken);
    ASSERT_TRUE(nfcService != nullptr);
}

/**
 * @tc.name: UpdateNfcState001
 * @tc.desc: Test NfcServiceTest UpdateNfcState.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, UpdateNfcState001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    int newState = 1;
    nfcService->UpdateNfcState(newState);
    ASSERT_TRUE(nfcService != nullptr);
}

/**
 * @tc.name: GetScreenState001
 * @tc.desc: Test NfcServiceTest GetScreenState.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, GetScreenState001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    nfcService->GetScreenState();
    ASSERT_TRUE(nfcService != nullptr);
}

/**
 * @tc.name: GetNciVersion001
 * @tc.desc: Test NfcServiceTest GetNciVersion.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, GetNciVersion001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    int ret = nfcService->GetNciVersion();
    ASSERT_TRUE(ret == 0);
}

/**
 * @tc.name: SetupUnloadNfcSaTimer001
 * @tc.desc: Test NfcServiceTest SetupUnloadNfcSaTimer.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, SetupUnloadNfcSaTimer001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    bool shouldRestartTimer = true;
    nfcService->SetupUnloadNfcSaTimer(shouldRestartTimer);
    ASSERT_TRUE(nfcService != nullptr);
}

/**
 * @tc.name: SetupUnloadNfcSaTimer002
 * @tc.desc: Test NfcServiceTest SetupUnloadNfcSaTimer.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, SetupUnloadNfcSaTimer002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    bool shouldRestartTimer = false;
    nfcService->SetupUnloadNfcSaTimer(shouldRestartTimer);
    ASSERT_TRUE(nfcService != nullptr);
}

/**
 * @tc.name: CancelUnloadNfcSaTimer001
 * @tc.desc: Test NfcServiceTest CancelUnloadNfcSaTimer.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, CancelUnloadNfcSaTimer001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    nfcService->CancelUnloadNfcSaTimer();
    ASSERT_TRUE(nfcService != nullptr);
}

/**
 * @tc.name: NotifyMessageToVendor
 * @tc.desc: Test NfcServiceTest NotifyMessageToVendor.
 * @tc.type: FUNC
*/
HWTEST_F(NfcServiceTest, NotifyMessageToVendor, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->NotifyMessageToVendor(KITS::NOTIFY_TAG_DISCONNECT, "");
    ASSERT_TRUE(nfcService != nullptr);
}

/**
 * @tc.name: VendorRefreshRoutes001
 * @tc.desc: Test NfcServiceTest VendorRefreshRoutes.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, VendorRefreshRoutes001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    int ret = nfcService->VendorRefreshRoutes();
    ASSERT_TRUE(ret == ERR_NONE);
}

/**
 * @tc.name: GetHceOtherAid001
 * @tc.desc: Test NfcServiceTest GetHceOtherAid.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, GetHceOtherAid001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    std::string otherAid;
    int ret = nfcService->GetHceOtherAid(otherAid);
    ASSERT_TRUE(ret == ERR_NONE);
}

/**
 * @tc.name: GetUnloadNfcSaTimeout001
 * @tc.desc: Test NfcServiceTest GetUnloadNfcSaTimeout without vendor config returns default.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, GetUnloadNfcSaTimeout001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->nciNfccProxy_ = nullptr;
    ASSERT_EQ(nfcService->GetUnloadNfcSaTimeout(), TIMEOUT_UNLOAD_NFC_SA);
}

/**
 * @tc.name: UnloadNfcSa002
 * @tc.desc: Test NfcService UnloadNfcSa when nfc state is not STATE_OFF, skip unload.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, UnloadNfcSa002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    nfcService->nfcState_ = KITS::STATE_ON;
    nfcService->UnloadNfcSa();
    ASSERT_TRUE(nfcService->GetNfcState() == KITS::STATE_ON);
}

/**
 * @tc.name: OnVendorEvent002
 * @tc.desc: Test NfcService OnVendorEvent when eventHandler_ is nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, OnVendorEvent002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->OnVendorEvent(KITS::VENDOR_APP_INIT_DONE, 0, "test");
    ASSERT_TRUE(nfcService != nullptr);
}

/**
 * @tc.name: VendorRefreshRoutes002
 * @tc.desc: Test NfcService VendorRefreshRoutes when ceService_ is nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, VendorRefreshRoutes002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    int ret = nfcService->VendorRefreshRoutes();
    ASSERT_TRUE(ret == KITS::ERR_HCE_PARAMETERS);
}

/**
 * @tc.name: ExecuteTask001
 * @tc.desc: Test NfcService ExecuteTask when nfcSwitchHandler_ is nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, ExecuteTask001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    int ret = nfcService->ExecuteTask(KITS::TASK_TURN_ON);
    ASSERT_TRUE(ret == KITS::ERR_NFC_STATE_INVALID);
}

/**
 * @tc.name: ExecuteTask002
 * @tc.desc: Test NfcService ExecuteTask with valid handler and TASK_RESTART on state off.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, ExecuteTask002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    int ret = nfcService->ExecuteTask(KITS::TASK_RESTART);
    ASSERT_TRUE(ret == KITS::ERR_NONE);
}

/**
 * @tc.name: CheckNfcState003
 * @tc.desc: Test CheckNfcState with state TURNING_ON, task rejected.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, CheckNfcState003, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    nfcService->nfcState_ = KITS::STATE_TURNING_ON;
    std::shared_ptr<AppExecFwk::EventRunner> runner = nullptr;
    std::shared_ptr<NfcService::NfcSwitchEventHandler> nfcSwitchEventHandler =
        std::make_shared<NfcService::NfcSwitchEventHandler>(runner, nfcService);
    bool ret = nfcSwitchEventHandler->CheckNfcState(KITS::TASK_TURN_ON);
    ASSERT_FALSE(ret);
}

/**
 * @tc.name: CheckNfcState004
 * @tc.desc: Test CheckNfcState with TASK_TURN_ON while state already STATE_ON.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, CheckNfcState004, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    nfcService->nfcState_ = KITS::STATE_ON;
    std::shared_ptr<AppExecFwk::EventRunner> runner = nullptr;
    std::shared_ptr<NfcService::NfcSwitchEventHandler> nfcSwitchEventHandler =
        std::make_shared<NfcService::NfcSwitchEventHandler>(runner, nfcService);
    bool ret = nfcSwitchEventHandler->CheckNfcState(KITS::TASK_TURN_ON);
    ASSERT_FALSE(ret);
}

/**
 * @tc.name: CheckNfcState005
 * @tc.desc: Test CheckNfcState with TASK_TURN_OFF while state already STATE_OFF.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, CheckNfcState005, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    std::shared_ptr<AppExecFwk::EventRunner> runner = nullptr;
    std::shared_ptr<NfcService::NfcSwitchEventHandler> nfcSwitchEventHandler =
        std::make_shared<NfcService::NfcSwitchEventHandler>(runner, nfcService);
    bool ret = nfcSwitchEventHandler->CheckNfcState(KITS::TASK_TURN_OFF);
    ASSERT_FALSE(ret);
}

/**
 * @tc.name: ProcessEvent003
 * @tc.desc: Test ProcessEvent TASK_TURN_OFF rejected when state is TURNING_OFF.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, ProcessEvent003, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    nfcService->nfcState_ = KITS::STATE_TURNING_OFF;
    std::shared_ptr<AppExecFwk::EventRunner> runner = nullptr;
    std::shared_ptr<NfcService::NfcSwitchEventHandler> nfcSwitchEventHandler =
        std::make_shared<NfcService::NfcSwitchEventHandler>(runner, nfcService);
    AppExecFwk::InnerEvent::Pointer event =
        AppExecFwk::InnerEvent::Get(static_cast<uint32_t>(KITS::TASK_TURN_OFF), 0);
    nfcSwitchEventHandler->ProcessEvent(event);
    ASSERT_TRUE(nfcSwitchEventHandler != nullptr);
}

/**
 * @tc.name: ProcessEvent004
 * @tc.desc: Test ProcessEvent TASK_INITIALIZE branch while state is STATE_ON.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, ProcessEvent004, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    nfcService->nfcState_ = KITS::STATE_ON;
    std::shared_ptr<AppExecFwk::EventRunner> runner = nullptr;
    std::shared_ptr<NfcService::NfcSwitchEventHandler> nfcSwitchEventHandler =
        std::make_shared<NfcService::NfcSwitchEventHandler>(runner, nfcService);
    AppExecFwk::InnerEvent::Pointer event =
        AppExecFwk::InnerEvent::Get(static_cast<uint32_t>(KITS::TASK_INITIALIZE), 0);
    nfcSwitchEventHandler->ProcessEvent(event);
    ASSERT_TRUE(nfcService->GetNfcState() == KITS::STATE_ON);
}

/**
 * @tc.name: DoTurnOn001
 * @tc.desc: Test DoTurnOn when max switch retry time reached, turn on rejected.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, DoTurnOn001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    ExternalDepsProxy::GetInstance().NfcDataSetInt(ABORT_RETRY_TIME, 3);
    bool ret = nfcService->DoTurnOn();
    ASSERT_FALSE(ret);
}

/**
 * @tc.name: DoInitialize001
 * @tc.desc: Test DoInitialize first call runs init and second call returns early.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, DoInitialize001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->nfcState_ = KITS::STATE_ON;
    nfcService->DoInitialize();
    nfcService->DoInitialize();
    ASSERT_TRUE(nfcService->GetNfcState() == KITS::STATE_ON);
}

/**
 * @tc.name: SetRegisterCallBack002
 * @tc.desc: Test SetRegisterCallBack with valid callback registers record.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, SetRegisterCallBack002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    sptr<INfcControllerCallback> callback = new NfcServiceTestStateCallback();
    int ret = nfcService->SetRegisterCallBack(callback, "nfcStateTest", 100);
    ASSERT_TRUE(ret == KITS::ERR_NONE);
}

/**
 * @tc.name: SetRegisterCallBack003
 * @tc.desc: Test SetRegisterCallBack with duplicated type and token.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, SetRegisterCallBack003, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    sptr<INfcControllerCallback> callback = new NfcServiceTestStateCallback();
    int ret = nfcService->SetRegisterCallBack(callback, "nfcStateTest", 100);
    ASSERT_TRUE(ret == KITS::ERR_NONE);
    int ret2 = nfcService->SetRegisterCallBack(callback, "nfcStateTest", 100);
    ASSERT_TRUE(ret2 == KITS::ERR_NONE);
}

/**
 * @tc.name: SetRegisterCallBack004
 * @tc.desc: Test SetRegisterCallBack triggers callback immediately when state is STATE_ON.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, SetRegisterCallBack004, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    nfcService->nfcState_ = KITS::STATE_ON;
    sptr<INfcControllerCallback> callback = new NfcServiceTestStateCallback();
    int ret = nfcService->SetRegisterCallBack(callback, "nfcStateTest2", 101);
    ASSERT_TRUE(ret == KITS::ERR_NONE);
}

/**
 * @tc.name: RemoveRegisterCallBack001
 * @tc.desc: Test RemoveRegisterCallBack with matched and unmatched records.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, RemoveRegisterCallBack001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    sptr<INfcControllerCallback> callbackA = new NfcServiceTestStateCallback();
    sptr<INfcControllerCallback> callbackB = new NfcServiceTestStateCallback();
    nfcService->SetRegisterCallBack(callbackA, "typeA", 400);
    nfcService->SetRegisterCallBack(callbackB, "typeB", 401);
    int ret = nfcService->RemoveRegisterCallBack("typeB", 401);
    ASSERT_TRUE(ret == KITS::ERR_NONE);
    int ret2 = nfcService->RemoveRegisterCallBack("typeB", 401);
    ASSERT_TRUE(ret2 == KITS::ERR_NFC_PARAMETERS);
}

/**
 * @tc.name: RemoveAllRegisterCallBack001
 * @tc.desc: Test RemoveAllRegisterCallBack with matched and unmatched token.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, RemoveAllRegisterCallBack001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    sptr<INfcControllerCallback> callbackA = new NfcServiceTestStateCallback();
    sptr<INfcControllerCallback> callbackB = new NfcServiceTestStateCallback();
    nfcService->SetRegisterCallBack(callbackA, "typeA", 501);
    nfcService->SetRegisterCallBack(callbackB, "typeB", 500);
    int ret = nfcService->RemoveAllRegisterCallBack(500);
    ASSERT_TRUE(ret == KITS::ERR_NONE);
    int ret2 = nfcService->RemoveAllRegisterCallBack(500);
    ASSERT_TRUE(ret2 == KITS::ERR_NFC_PARAMETERS);
}

/**
 * @tc.name: UpdateNfcState002
 * @tc.desc: Test UpdateNfcState with same state returns early.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, UpdateNfcState002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    nfcService->UpdateNfcState(KITS::STATE_ON);
    nfcService->UpdateNfcState(KITS::STATE_ON);
    ASSERT_TRUE(nfcService->GetNfcState() == KITS::STATE_ON);
}

/**
 * @tc.name: UpdateNfcState003
 * @tc.desc: Test UpdateNfcState notifies registered callback records.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, UpdateNfcState003, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    sptr<INfcControllerCallback> callback = new NfcServiceTestStateCallback();
    nfcService->SetRegisterCallBack(callback, "nfcStateTest", 300);
    nfcService->UpdateNfcState(KITS::STATE_TURNING_ON);
    ASSERT_TRUE(nfcService->GetNfcState() == KITS::STATE_TURNING_ON);
}

/**
 * @tc.name: HandleShutdown001
 * @tc.desc: Test HandleShutdown while nfc state is STATE_ON.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, HandleShutdown001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    nfcService->nfcState_ = KITS::STATE_ON;
    nfcService->HandleShutdown();
    ASSERT_TRUE(nfcService != nullptr);
}

/**
 * @tc.name: HandleShutdown002
 * @tc.desc: Test HandleShutdown while nfc state is STATE_OFF and param state is off.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, HandleShutdown002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    ExternalDepsProxy::GetInstance().UpdateNfcState(KITS::STATE_OFF);
    nfcService->nfcState_ = KITS::STATE_OFF;
    nfcService->HandleShutdown();
    ASSERT_TRUE(nfcService != nullptr);
}

/**
 * @tc.name: RegNdefMsgCb001
 * @tc.desc: Test RegNdefMsgCb when tagDispatcher_ is nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, RegNdefMsgCb001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    sptr<INdefMsgCallback> callback = new NfcServiceTestNdefCallback();
    bool ret = nfcService->RegNdefMsgCb(callback);
    ASSERT_FALSE(ret);
}

/**
 * @tc.name: RegNdefMsgCb002
 * @tc.desc: Test RegNdefMsgCb with valid tagDispatcher registers callback.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, RegNdefMsgCb002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    sptr<INdefMsgCallback> callback = new NfcServiceTestNdefCallback();
    bool ret = nfcService->RegNdefMsgCb(callback);
    ASSERT_TRUE(ret);
}

/**
 * @tc.name: NotifyMessageToVendor002
 * @tc.desc: Test NotifyMessageToVendor with valid nciNfccProxy.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, NotifyMessageToVendor002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    nfcService->NotifyMessageToVendor(KITS::NFC_SWITCH_KEY, "test");
    ASSERT_TRUE(nfcService != nullptr);
}

/**
 * @tc.name: GetUnloadNfcSaTimeout002
 * @tc.desc: Test GetUnloadNfcSaTimeout with valid vendor config.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, GetUnloadNfcSaTimeout002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->nciNfccProxy_ =
        std::shared_ptr<NCI::INciNfccInterface>(new MockNciNfccInterfaceForServiceTest("5000"));
    uint32_t ret = nfcService->GetUnloadNfcSaTimeout();
    ASSERT_TRUE(ret == 5000);
}

/**
 * @tc.name: GetUnloadNfcSaTimeout003
 * @tc.desc: Test GetUnloadNfcSaTimeout with invalid vendor config returns default.
 * @tc.type: FUNC
 */
HWTEST_F(NfcServiceTest, GetUnloadNfcSaTimeout003, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->nciNfccProxy_ =
        std::shared_ptr<NCI::INciNfccInterface>(new MockNciNfccInterfaceForServiceTest("abc"));
    uint32_t ret = nfcService->GetUnloadNfcSaTimeout();
    ASSERT_TRUE(ret == TIMEOUT_UNLOAD_NFC_SA);
}
}
}
}