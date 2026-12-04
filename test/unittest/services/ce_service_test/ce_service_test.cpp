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

#include "ce_service.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class CeServiceTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void CeServiceTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase CeServiceTest." << std::endl;
}

void CeServiceTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase CeServiceTest." << std::endl;
}

void CeServiceTest::SetUp()
{
    std::cout << " SetUp CeServiceTest." << std::endl;
}

void CeServiceTest::TearDown()
{
    std::cout << " TearDown CeServiceTest." << std::endl;
}

/**
 * @tc.name: RegHceCmdCallback001
 * @tc.desc: Test CeServiceTest RegHceCmdCallback.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, RegHceCmdCallback001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    const sptr<KITS::IHceCmdCallback> callback = nullptr;
    const std::string type = "";
    Security::AccessToken::AccessTokenID callerToken = 0;
    bool regHceCmdCallback = ceService->RegHceCmdCallback(callback, type, callerToken);
    ASSERT_TRUE(regHceCmdCallback == false);
}

/**
 * @tc.name: SendHostApduData001
 * @tc.desc: Test CeServiceTest SendHostApduData.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, SendHostApduData001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    std::string hexCmdData = "";
    bool raw = false;
    std::string hexRespData = "";
    Security::AccessToken::AccessTokenID callerToken = 0;
    bool sendHostApduData = ceService->SendHostApduData(hexCmdData, raw, hexRespData, callerToken);
    ASSERT_TRUE(sendHostApduData == false);
}

/**
 * @tc.name: SendHostApduData002
 * @tc.desc: Test CeServiceTest SendHostApduData.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, SendHostApduData002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    std::string hexCmdData = "";
    bool raw = false;
    std::string hexRespData = "";
    Security::AccessToken::AccessTokenID callerToken = 0;
    bool sendHostApduData = ceService->SendHostApduData(hexCmdData, raw, hexRespData, callerToken);
    ASSERT_TRUE(sendHostApduData == false);
}

/**
 * @tc.name: InitConfigAidRouting001
 * @tc.desc: Test CeServiceTest InitConfigAidRouting.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, InitConfigAidRouting001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    std::weak_ptr<CeService> ceService = nfcService->GetCeService();
    bool ret = ceService.lock()->InitConfigAidRouting(true);
    ASSERT_TRUE(ret);
}

/**
 * @tc.name: InitConfigAidRouting002
 * @tc.desc: Test CeServiceTest InitConfigAidRouting.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, InitConfigAidRouting002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    bool ret = ceService->InitConfigAidRouting(true);
    ASSERT_TRUE(!ret);
}

/**
 * @tc.name: InitConfigAidRouting003
 * @tc.desc: Test CeServiceTest InitConfigAidRouting.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, InitConfigAidRouting003, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    nfcService->Initialize();
    bool ret = ceService->InitConfigAidRouting(true);
    ASSERT_TRUE(!ret);
}

/**
 * @tc.name: OnDefaultPaymentServiceChange001
 * @tc.desc: Test CeServiceTest OnDefaultPaymentServiceChange.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, OnDefaultPaymentServiceChange001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    sptr<KITS::IHceCmdCallback> callback = nullptr;
    std::string type = "";
    Security::AccessToken::AccessTokenID callerToken = 0;
    ceService->OnDefaultPaymentServiceChange();
    bool regHceCmdCallback = ceService->RegHceCmdCallback(callback, type, callerToken);
    ASSERT_TRUE(regHceCmdCallback == false);
}

/**
 * @tc.name: OnAppAddOrChangeOrRemove001
 * @tc.desc: Test CeServiceTest OnAppAddOrChangeOrRemove.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, OnAppAddOrChangeOrRemove001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    std::shared_ptr<EventFwk::CommonEventData> data = nullptr;
    sptr<KITS::IHceCmdCallback> callback = nullptr;
    std::string type = "";
    Security::AccessToken::AccessTokenID callerToken = 0;
    ceService->OnAppAddOrChangeOrRemove(data);
    bool regHceCmdCallback = ceService->RegHceCmdCallback(callback, type, callerToken);
    ASSERT_TRUE(regHceCmdCallback == false);
}

/**
 * @tc.name: OnAppAddOrChangeOrRemove002
 * @tc.desc: Test CeServiceTest OnAppAddOrChangeOrRemove.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, OnAppAddOrChangeOrRemove002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    std::weak_ptr<CeService> ceService = nfcService->GetCeService();
    ceService.lock()->Initialize();
    std::shared_ptr<EventFwk::CommonEventData> data = std::make_shared<EventFwk::CommonEventData>();
    sptr<KITS::IHceCmdCallback> callback = nullptr;
    std::string type = "";
    Security::AccessToken::AccessTokenID callerToken = 0;
    ceService.lock()->OnAppAddOrChangeOrRemove(data);
    bool regHceCmdCallback = ceService.lock()->RegHceCmdCallback(callback, type, callerToken);
    ASSERT_TRUE(regHceCmdCallback == false);
}

/**
 * @tc.name: OnAppAddOrChangeOrRemove003
 * @tc.desc: Test CeServiceTest OnAppAddOrChangeOrRemove.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, OnAppAddOrChangeOrRemove003, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    std::shared_ptr<EventFwk::CommonEventData> data = std::make_shared<EventFwk::CommonEventData>();
    AAFwk::Want want;
    want.SetAction(EventFwk::CommonEventSupport::COMMON_EVENT_PACKAGE_ADDED);
    data->SetWant(want);
    ceService->OnAppAddOrChangeOrRemove(data);
    ASSERT_TRUE(ceService != nullptr);
}

/**
 * @tc.name: OnAppAddOrChangeOrRemove004
 * @tc.desc: Test CeServiceTest OnAppAddOrChangeOrRemove.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, OnAppAddOrChangeOrRemove004, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    std::shared_ptr<EventFwk::CommonEventData> data = std::make_shared<EventFwk::CommonEventData>();
    AAFwk::Want want;
    want.SetAction(EventFwk::CommonEventSupport::COMMON_EVENT_PACKAGE_CHANGED);
    data->SetWant(want);
    ceService->OnAppAddOrChangeOrRemove(data);
    ASSERT_TRUE(ceService != nullptr);
}

/**
 * @tc.name: OnAppAddOrChangeOrRemove005
 * @tc.desc: Test CeServiceTest OnAppAddOrChangeOrRemove.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, OnAppAddOrChangeOrRemove005, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    std::shared_ptr<EventFwk::CommonEventData> data = std::make_shared<EventFwk::CommonEventData>();
    AAFwk::Want want;
    want.SetAction(EventFwk::CommonEventSupport::COMMON_EVENT_PACKAGE_REMOVED);
    data->SetWant(want);
    ceService->OnAppAddOrChangeOrRemove(data);
    ASSERT_TRUE(ceService != nullptr);
}

/**
 * @tc.name: OnAppAddOrChangeOrRemove006
 * @tc.desc: Test CeServiceTest OnAppAddOrChangeOrRemove.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, OnAppAddOrChangeOrRemove006, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    std::shared_ptr<EventFwk::CommonEventData> data = std::make_shared<EventFwk::CommonEventData>();
    AAFwk::Want want;
    want.SetAction(EventFwk::CommonEventSupport::COMMON_EVENT_USER_PRESENT);
    data->SetWant(want);
    ceService->OnAppAddOrChangeOrRemove(data);
    ASSERT_TRUE(ceService != nullptr);
}

/**
 * @tc.name: OnAppAddOrChangeOrRemove007
 * @tc.desc: Test CeServiceTest OnAppAddOrChangeOrRemove.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, OnAppAddOrChangeOrRemove007, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    std::shared_ptr<EventFwk::CommonEventData> data = std::make_shared<EventFwk::CommonEventData>();
    AAFwk::Want want;
    want.SetAction(EventFwk::CommonEventSupport::COMMON_EVENT_PACKAGE_ADDED);
    ElementName element("123", "456", "789");
    want.SetElement(element);
    data->SetWant(want);
    ceService->OnAppAddOrChangeOrRemove(data);
    ASSERT_TRUE(ceService != nullptr);
}

/**
 * @tc.name: OnAppAddOrChangeOrRemove008
 * @tc.desc: Test CeServiceTest OnAppAddOrChangeOrRemove.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, OnAppAddOrChangeOrRemove008, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    std::shared_ptr<EventFwk::CommonEventData> data = std::make_shared<EventFwk::CommonEventData>();
    AAFwk::Want want;
    want.SetAction(EventFwk::CommonEventSupport::COMMON_EVENT_PACKAGE_ADDED);
    ElementName element("123", "456", "789");
    want.SetElement(element);
    data->SetWant(want);
    ceService->OnAppAddOrChangeOrRemove(data);
    ASSERT_TRUE(ceService != nullptr);
}

/**
 * @tc.name: ConfigRoutingAndCommit001
 * @tc.desc: Test CeServiceTest ConfigRoutingAndCommit.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, ConfigRoutingAndCommit001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    sptr<KITS::IHceCmdCallback> callback = nullptr;
    std::string type = "";
    Security::AccessToken::AccessTokenID callerToken = 0;
    ceService->ConfigRoutingAndCommit();
    bool regHceCmdCallback = ceService->RegHceCmdCallback(callback, type, callerToken);
    ASSERT_TRUE(regHceCmdCallback == false);
}

/**
 * @tc.name: ConfigRoutingAndCommit002
 * @tc.desc: Test CeServiceTest ConfigRoutingAndCommit.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, ConfigRoutingAndCommit002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    sptr<KITS::IHceCmdCallback> callback = nullptr;
    std::string type = "";
    Security::AccessToken::AccessTokenID callerToken = 0;
    ceService->ConfigRoutingAndCommit();
    bool regHceCmdCallback = ceService->RegHceCmdCallback(callback, type, callerToken);
    ASSERT_TRUE(regHceCmdCallback == false);
}

/**
 * @tc.name: HandleFieldDeactivated001
 * @tc.desc: Test CeServiceTest HandleFieldDeactivated.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, HandleFieldDeactivated001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    sptr<KITS::IHceCmdCallback> callback = nullptr;
    std::string type = "";
    Security::AccessToken::AccessTokenID callerToken = 0;
    ceService->HandleFieldDeactivated();
    bool regHceCmdCallback = ceService->RegHceCmdCallback(callback, type, callerToken);
    ASSERT_TRUE(regHceCmdCallback == false);
}

/**
 * @tc.name: HandleFieldDeactivated002
 * @tc.desc: Test CeServiceTest HandleFieldDeactivated.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, HandleFieldDeactivated002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    sptr<KITS::IHceCmdCallback> callback = nullptr;
    std::string type = "";
    Security::AccessToken::AccessTokenID callerToken = 0;
    ceService->HandleFieldDeactivated();
    ceService->HandleFieldDeactivated();
    bool regHceCmdCallback = ceService->RegHceCmdCallback(callback, type, callerToken);
    ASSERT_TRUE(regHceCmdCallback == false);
}

/**
 * @tc.name: OnCardEmulationData001
 * @tc.desc: Test CeServiceTest OnCardEmulationData.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, OnCardEmulationData001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    std::vector<uint8_t> data;
    sptr<KITS::IHceCmdCallback> callback = nullptr;
    std::string type = "";
    Security::AccessToken::AccessTokenID callerToken = 0;
    ceService->OnCardEmulationData(data);
    bool regHceCmdCallback = ceService->RegHceCmdCallback(callback, type, callerToken);
    ASSERT_TRUE(regHceCmdCallback == false);
}

/**
 * @tc.name: OnCardEmulationData002
 * @tc.desc: Test CeServiceTest OnCardEmulationData.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, OnCardEmulationData002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    std::vector<uint8_t> data;
    sptr<KITS::IHceCmdCallback> callback = nullptr;
    std::string type = "";
    Security::AccessToken::AccessTokenID callerToken = 0;
    ceService->OnCardEmulationData(data);
    bool regHceCmdCallback = ceService->RegHceCmdCallback(callback, type, callerToken);
    ASSERT_TRUE(regHceCmdCallback == false);
}

/**
 * @tc.name: OnCardEmulationActivated001
 * @tc.desc: Test CeServiceTest OnCardEmulationActivated.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, OnCardEmulationActivated001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    sptr<KITS::IHceCmdCallback> callback = nullptr;
    std::string type = "";
    Security::AccessToken::AccessTokenID callerToken = 0;
    ceService->OnCardEmulationActivated();
    bool regHceCmdCallback = ceService->RegHceCmdCallback(callback, type, callerToken);
    ASSERT_TRUE(regHceCmdCallback == false);
}

/**
 * @tc.name: OnCardEmulationActivated002
 * @tc.desc: Test CeServiceTest OnCardEmulationActivated.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, OnCardEmulationActivated002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    sptr<KITS::IHceCmdCallback> callback = nullptr;
    std::string type = "";
    Security::AccessToken::AccessTokenID callerToken = 0;
    ceService->OnCardEmulationActivated();
    bool regHceCmdCallback = ceService->RegHceCmdCallback(callback, type, callerToken);
    ASSERT_TRUE(regHceCmdCallback == false);
}

/**
 * @tc.name: OnCardEmulationDeactivated001
 * @tc.desc: Test CeServiceTest OnCardEmulationDeactivated.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, OnCardEmulationDeactivated001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    sptr<KITS::IHceCmdCallback> callback = nullptr;
    std::string type = "";
    Security::AccessToken::AccessTokenID callerToken = 0;
    ceService->OnCardEmulationDeactivated();
    bool regHceCmdCallback = ceService->RegHceCmdCallback(callback, type, callerToken);
    ASSERT_TRUE(regHceCmdCallback == false);
}

/**
 * @tc.name: OnCardEmulationDeactivated002
 * @tc.desc: Test CeServiceTest OnCardEmulationDeactivated.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, OnCardEmulationDeactivated002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    sptr<KITS::IHceCmdCallback> callback = nullptr;
    std::string type = "";
    Security::AccessToken::AccessTokenID callerToken = 0;
    ceService->OnCardEmulationDeactivated();
    bool regHceCmdCallback = ceService->RegHceCmdCallback(callback, type, callerToken);
    ASSERT_TRUE(regHceCmdCallback == false);
}

/**
 * @tc.name: PublishFieldOnOrOffCommonEvent001
 * @tc.desc: Test CeServiceTest PublishFieldOnOrOffCommonEvent.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, PublishFieldOnOrOffCommonEvent001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    bool isFieldOn = false;
    sptr<KITS::IHceCmdCallback> callback = nullptr;
    std::string type = "";
    Security::AccessToken::AccessTokenID callerToken = 0;
    ceService->PublishFieldOnOrOffCommonEvent(isFieldOn);
    bool regHceCmdCallback = ceService->RegHceCmdCallback(callback, type, callerToken);
    ASSERT_TRUE(regHceCmdCallback == false);
}

/**
 * @tc.name: PublishFieldOnOrOffCommonEvent002
 * @tc.desc: Test CeServiceTest PublishFieldOnOrOffCommonEvent.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, PublishFieldOnOrOffCommonEvent002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    bool isFieldOn = true;
    sptr<KITS::IHceCmdCallback> callback = nullptr;
    std::string type = "";
    Security::AccessToken::AccessTokenID callerToken = 0;
    ceService->PublishFieldOnOrOffCommonEvent(isFieldOn);
    bool regHceCmdCallback = ceService->RegHceCmdCallback(callback, type, callerToken);
    ASSERT_TRUE(regHceCmdCallback == false);
}

/**
 * @tc.name: UnRegHceCmdCallback001
 * @tc.desc: Test CeServiceTest UnRegHceCmdCallback.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, UnRegHceCmdCallback001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    const std::string type = "";
    Security::AccessToken::AccessTokenID callerToken = 0;
    bool unRegHceCmdCallback = ceService->UnRegHceCmdCallback(type, callerToken);
    ASSERT_TRUE(unRegHceCmdCallback == false);
}

/**
 * @tc.name: UnRegAllCallback001
 * @tc.desc: Test CeServiceTest UnRegAllCallback.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, UnRegAllCallback001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    Security::AccessToken::AccessTokenID callerToken = 0;
    bool unRegAllCallback = ceService->UnRegAllCallback(callerToken);
    ASSERT_TRUE(unRegAllCallback == false);
}

/**
 * @tc.name: UnRegAllCallback002
 * @tc.desc: Test CeServiceTest UnRegAllCallback.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, UnRegAllCallback002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    Security::AccessToken::AccessTokenID callerToken = 0;
    bool unRegAllCallback = ceService->UnRegAllCallback(callerToken);
    ASSERT_TRUE(unRegAllCallback == false);
}

/**
 * @tc.name: HandleFieldActivated001
 * @tc.desc: Test CeServiceTest HandleFieldActivated.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, HandleFieldActivated001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    Security::AccessToken::AccessTokenID callerToken = 0;
    ceService->HandleFieldActivated();
    bool unRegAllCallback = ceService->UnRegAllCallback(callerToken);
    ASSERT_TRUE(unRegAllCallback == false);
}

/**
 * @tc.name: HandleFieldActivated002
 * @tc.desc: Test CeServiceTest HandleFieldActivated.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, HandleFieldActivated002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    Security::AccessToken::AccessTokenID callerToken = 0;
    ceService->HandleFieldActivated();
    bool unRegAllCallback = ceService->UnRegAllCallback(callerToken);
    ASSERT_TRUE(unRegAllCallback == false);
}

/**
 * @tc.name: HandleWhenRemoteDie001
 * @tc.desc: Test CeServiceTest HandleWhenRemoteDie.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, HandleWhenRemoteDie001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    Security::AccessToken::AccessTokenID callerToken = 0;
    bool res = ceService->HandleWhenRemoteDie(callerToken);
    ASSERT_TRUE(res == false);
}

/**
 * @tc.name: SearchElementByAid001
 * @tc.desc: Test CeServiceTest SearchElementByAid.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, SearchElementByAid001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    std::string aid = "";
    ElementName aidElement;
    ceService->SearchElementByAid(aid, aidElement);
    ASSERT_TRUE(ceService != nullptr);
}

/**
 * @tc.name: SearchElementByAid002
 * @tc.desc: Test CeServiceTest SearchElementByAid.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, SearchElementByAid002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Initialize();
    std::string aid = "123";
    ElementName aidElement;
    ceService->SearchElementByAid(aid, aidElement);
    ASSERT_TRUE(ceService != nullptr);
}

/**
 * @tc.name: StartHce001
 * @tc.desc: Test CeServiceTest StartHce.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, StartHce001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ElementName element;
    std::vector<std::string> aids;
    bool res = ceService->StartHce(element, aids);
    ASSERT_TRUE(!res);
}

/**
 * @tc.name: StartHce002
 * @tc.desc: Test CeServiceTest StartHce.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, StartHce002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ElementName element;
    std::vector<std::string> aids;
    bool res = ceService->StartHce(element, aids);
    ASSERT_TRUE(!res);
}

/**
 * @tc.name: GetDefaultPaymentType001
 * @tc.desc: Test CeServiceTest GetDefaultPaymentType.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, GetDefaultPaymentType001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->GetDefaultPaymentType();
    ASSERT_TRUE(ceService);
}

/**
 * @tc.name: HandleDataShareReady001
 * @tc.desc: Test CeServiceTest HandleDataShareReady.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, HandleDataShareReady001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ASSERT_TRUE(ceService != nullptr);
    ceService->HandleDataShareReady();
}

/**
 * @tc.name: UpdateDefaultPaymentType
 * @tc.desc: Test CeServiceTest UpdateDefaultPaymentType.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, UpdateDefaultPaymentType, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->UpdateDefaultPaymentType();
    ASSERT_TRUE(ceService != nullptr);
}

/**
 * @tc.name: HandleAppStateChange001
 * @tc.desc: Test CeServiceTest HandleAppStateChange.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, HandleAppStateChange001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ASSERT_TRUE(ceService != nullptr);
    ceService->HandleAppStateChanged("", "", 0);
}

/**
 * @tc.name: HandleAppStateChange002
 * @tc.desc: Test CeServiceTest HandleAppStateChange.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, HandleAppStateChange002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ASSERT_TRUE(ceService != nullptr);
    ceService->HandleAppStateChanged("test", "test", 0);
}

/**
 * @tc.name: UpdateDefaultPaymentBundleInstalledStatus001
 * @tc.desc: Test CeServiceTest UpdateDefaultPaymentBundleInstalledStatus.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, UpdateDefaultPaymentBundleInstalledStatus001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    bool installed = true;
    ceService->UpdateDefaultPaymentBundleInstalledStatus(installed);
    ASSERT_TRUE(ceService != nullptr);
}

/**
 * @tc.name: UpdateDefaultPaymentElement001
 * @tc.desc: Test CeServiceTest UpdateDefaultPaymentElement.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, UpdateDefaultPaymentElement001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ElementName element;
    ceService->UpdateDefaultPaymentElement(element);
    ASSERT_TRUE(ceService != nullptr);
}

/**
 * @tc.name: HandleOtherAidConflicted001
 * @tc.desc: Test CeServiceTest HandleOtherAidConflicted.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, HandleOtherAidConflicted001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    std::vector<AppDataParser::HceAppAidInfo> hceApps;
    ceService->HandleOtherAidConflicted(hceApps);
    ASSERT_TRUE(ceService != nullptr);
}

/**
 * @tc.name: Deinitialize001
 * @tc.desc: Test CeServiceTest Deinitialize.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, Deinitialize001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->Deinitialize();
    ASSERT_TRUE(ceService != nullptr);
}

/**
 * @tc.name: SetHceInfo001
 * @tc.desc: Test CeServiceTest SetHceInfo.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, SetHceInfo001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    std::vector<std::string> aid;
    ElementName element;
    ceService->SetHceInfo(element, aid);
    ASSERT_TRUE(ceService != nullptr);
}

/**
 * @tc.name: ClearHceInfo001
 * @tc.desc: Test CeServiceTest ClearHceInfo.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, ClearHceInfo001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->ClearHceInfo();
    ASSERT_TRUE(ceService != nullptr);
}

/**
 * @tc.name: StopHce001
 * @tc.desc: Test CeServiceTest StopHce.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, StopHce001, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = nullptr;
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    Security::AccessToken::AccessTokenID callerToken = static_cast<Security::AccessToken::AccessTokenID>(0);
    ElementName element;
    bool ret = ceService->StopHce(element, callerToken);
    ASSERT_TRUE(ret);
}

/**
 * @tc.name: RegHceCmdCallback002
 * @tc.desc: Test CeService RegHceCmdCallback with null host card emulation manager.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, RegHceCmdCallback002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    sptr<KITS::IHceCmdCallback> callback = nullptr;
    bool res = ceService->RegHceCmdCallback(callback, "", 0);
    ASSERT_TRUE(res == false);
    ASSERT_TRUE(ceService->hostCardEmulationManager_ == nullptr);
}

/**
 * @tc.name: InitConfigAidRouting004
 * @tc.desc: Test CeService InitConfigAidRouting with unchanged aid entries.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, InitConfigAidRouting004, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    std::weak_ptr<CeService> ceService = nfcService->GetCeService();
    bool first = ceService.lock()->InitConfigAidRouting(true);
    ASSERT_TRUE(first == true);
    bool second = ceService.lock()->InitConfigAidRouting(false);
    ASSERT_TRUE(second == false);
}

/**
 * @tc.name: OnDefaultPaymentServiceChange002
 * @tc.desc: Test CeService OnDefaultPaymentServiceChange while nfc disabled.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, OnDefaultPaymentServiceChange002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    std::weak_ptr<CeService> ceService = nfcService->GetCeService();
    ceService.lock()->UpdateDefaultPaymentElement(ElementName("", "aaa", "bbb", ""));
    ceService.lock()->OnDefaultPaymentServiceChange();
    ASSERT_TRUE(ceService.lock() != nullptr);
}

/**
 * @tc.name: OnDefaultPaymentServiceChange003
 * @tc.desc: Test CeService OnDefaultPaymentServiceChange while nfc enabled.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, OnDefaultPaymentServiceChange003, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    nfcService->nfcState_ = KITS::STATE_ON;
    std::weak_ptr<CeService> ceService = nfcService->GetCeService();
    ceService.lock()->UpdateDefaultPaymentElement(ElementName("", "aaa", "bbb", ""));
    ceService.lock()->OnDefaultPaymentServiceChange();
    ASSERT_TRUE(nfcService->GetNfcState() == KITS::STATE_ON);
    nfcService->nfcState_ = KITS::STATE_OFF;
}

/**
 * @tc.name: OnAppAddOrChangeOrRemove009
 * @tc.desc: Test CeService OnAppAddOrChangeOrRemove removed event of payment bundle.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, OnAppAddOrChangeOrRemove009, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    std::weak_ptr<CeService> ceService = nfcService->GetCeService();
    ceService.lock()->UpdateDefaultPaymentElement(ElementName("", "123", "456", ""));
    std::shared_ptr<EventFwk::CommonEventData> data = std::make_shared<EventFwk::CommonEventData>();
    AAFwk::Want want;
    want.SetAction(EventFwk::CommonEventSupport::COMMON_EVENT_PACKAGE_REMOVED);
    want.SetElement(ElementName("", "123", "456", "789"));
    data->SetWant(want);
    ceService.lock()->OnAppAddOrChangeOrRemove(data);
    ASSERT_TRUE(ceService.lock() != nullptr);
}

/**
 * @tc.name: OnAppAddOrChangeOrRemove010
 * @tc.desc: Test CeService OnAppAddOrChangeOrRemove added event of payment bundle.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, OnAppAddOrChangeOrRemove010, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    std::weak_ptr<CeService> ceService = nfcService->GetCeService();
    ceService.lock()->UpdateDefaultPaymentElement(ElementName("", "123", "456", ""));
    std::shared_ptr<EventFwk::CommonEventData> data = std::make_shared<EventFwk::CommonEventData>();
    AAFwk::Want want;
    want.SetAction(EventFwk::CommonEventSupport::COMMON_EVENT_PACKAGE_ADDED);
    want.SetElement(ElementName("", "123", "456", "789"));
    data->SetWant(want);
    ceService.lock()->OnAppAddOrChangeOrRemove(data);
    ASSERT_TRUE(ceService.lock() != nullptr);
}

/**
 * @tc.name: OnAppAddOrChangeOrRemove011
 * @tc.desc: Test CeService OnAppAddOrChangeOrRemove other app event in on state.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, OnAppAddOrChangeOrRemove011, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    nfcService->nfcState_ = KITS::STATE_ON;
    std::weak_ptr<CeService> ceService = nfcService->GetCeService();
    ceService.lock()->UpdateDefaultPaymentElement(ElementName("", "123", "456", ""));
    std::shared_ptr<EventFwk::CommonEventData> data = std::make_shared<EventFwk::CommonEventData>();
    AAFwk::Want want;
    want.SetAction(EventFwk::CommonEventSupport::COMMON_EVENT_PACKAGE_ADDED);
    want.SetElement(ElementName("", "other", "otherAbility", ""));
    data->SetWant(want);
    ceService.lock()->OnAppAddOrChangeOrRemove(data);
    ASSERT_TRUE(nfcService->GetNfcState() == KITS::STATE_ON);
    nfcService->nfcState_ = KITS::STATE_OFF;
}

/**
 * @tc.name: GetDefaultPaymentType002
 * @tc.desc: Test CeService GetDefaultPaymentType with uninstalled bundle.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, GetDefaultPaymentType002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->UpdateDefaultPaymentElement(ElementName("", "x", "y", ""));
    ceService->UpdateDefaultPaymentBundleInstalledStatus(false);
    KITS::DefaultPaymentType type = ceService->GetDefaultPaymentType();
    ASSERT_TRUE(type == KITS::DefaultPaymentType::TYPE_UNINSTALLED);
}

/**
 * @tc.name: GetDefaultPaymentType003
 * @tc.desc: Test CeService GetDefaultPaymentType with null ce proxy.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, GetDefaultPaymentType003, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->UpdateDefaultPaymentElement(ElementName("", "x", "y", ""));
    ceService->UpdateDefaultPaymentBundleInstalledStatus(true);
    KITS::DefaultPaymentType type = ceService->GetDefaultPaymentType();
    ASSERT_TRUE(type == KITS::DefaultPaymentType::TYPE_UNINSTALLED);
}

/**
 * @tc.name: GetDefaultPaymentType004
 * @tc.desc: Test CeService GetDefaultPaymentType fallback to ese.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, GetDefaultPaymentType004, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    std::weak_ptr<CeService> ceService = nfcService->GetCeService();
    ceService.lock()->UpdateDefaultPaymentElement(ElementName("", "xyz", "y", ""));
    ceService.lock()->UpdateDefaultPaymentBundleInstalledStatus(true);
    KITS::DefaultPaymentType type = ceService.lock()->GetDefaultPaymentType();
    ASSERT_TRUE(type == KITS::DefaultPaymentType::TYPE_ESE);
}

/**
 * @tc.name: UpdateDefaultPaymentType002
 * @tc.desc: Test CeService UpdateDefaultPaymentType with changed payment type.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, UpdateDefaultPaymentType002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->UpdateDefaultPaymentElement(ElementName("", "x", "y", ""));
    bool ret = ceService->UpdateDefaultPaymentType();
    ASSERT_TRUE(ret == true);
}

/**
 * @tc.name: HandleAppStateChanged003
 * @tc.desc: Test CeService HandleAppStateChanged with foreground state.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, HandleAppStateChanged003, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->SetHceInfo(ElementName("", "b", "a", ""), std::vector<std::string> {"aid"});
    ceService->HandleAppStateChanged("b", "a",
        static_cast<int32_t>(AppExecFwk::ApplicationState::APP_STATE_FOREGROUND));
    ASSERT_TRUE(ceService != nullptr);
}

/**
 * @tc.name: HandleAppStateChanged004
 * @tc.desc: Test CeService HandleAppStateChanged with background state.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, HandleAppStateChanged004, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->SetHceInfo(ElementName("", "b", "a", ""), std::vector<std::string> {"aid"});
    ceService->HandleAppStateChanged("b", "a", 0);
    ASSERT_TRUE(ceService != nullptr);
}

/**
 * @tc.name: SearchElementByAid003
 * @tc.desc: Test CeService SearchElementByAid with aid exceeds max length.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, SearchElementByAid003, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ElementName aidElement;
    ceService->SearchElementByAid(std::string(129, 'a'), aidElement);
    ASSERT_TRUE(aidElement.GetBundleName() == "");
}

/**
 * @tc.name: SearchElementByAid004
 * @tc.desc: Test CeService SearchElementByAid return foreground element for dynamic aid.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, SearchElementByAid004, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = nullptr;
    std::shared_ptr<CeService> ceService = std::make_shared<CeService>(nfcService, nciCeProxy);
    ceService->SetHceInfo(ElementName("", "bundleA", "abilityA", ""), std::vector<std::string> {"aidX"});
    ElementName aidElement;
    ceService->SearchElementByAid("aidX", aidElement);
    ASSERT_TRUE(aidElement.GetBundleName() == "bundleA");
}

/**
 * @tc.name: HandleFieldActivated003
 * @tc.desc: Test CeService HandleFieldActivated with null event handler.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, HandleFieldActivated003, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    nfcService->eventHandler_ = nullptr;
    std::weak_ptr<CeService> ceService = nfcService->GetCeService();
    ceService.lock()->HandleFieldActivated();
    ASSERT_TRUE(nfcService->eventHandler_ == nullptr);
}

/**
 * @tc.name: HandleFieldActivated004
 * @tc.desc: Test CeService HandleFieldActivated reset invalid last field on time.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, HandleFieldActivated004, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    std::weak_ptr<CeService> ceService = nfcService->GetCeService();
    ceService.lock()->lastFieldOnTime_ = UINT64_MAX;
    ceService.lock()->HandleFieldActivated();
    ASSERT_TRUE(ceService.lock()->lastFieldOnTime_ == 0);
}

/**
 * @tc.name: HandleFieldDeactivated003
 * @tc.desc: Test CeService HandleFieldDeactivated with null event handler.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, HandleFieldDeactivated003, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    nfcService->eventHandler_ = nullptr;
    std::weak_ptr<CeService> ceService = nfcService->GetCeService();
    ceService.lock()->HandleFieldDeactivated();
    ASSERT_TRUE(nfcService->eventHandler_ == nullptr);
}

/**
 * @tc.name: StartHce003
 * @tc.desc: Test CeService StartHce when nfc enabled.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, StartHce003, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    nfcService->nfcState_ = KITS::STATE_ON;
    std::weak_ptr<CeService> ceService = nfcService->GetCeService();
    bool res = ceService.lock()->StartHce(ElementName("", "b", "a", ""), std::vector<std::string> {"aid"});
    ASSERT_TRUE(res == true);
    nfcService->nfcState_ = KITS::STATE_OFF;
}

/**
 * @tc.name: StopHce002
 * @tc.desc: Test CeService StopHce with non foreground element.
 * @tc.type: FUNC
 */
HWTEST_F(CeServiceTest, StopHce002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->Initialize();
    std::weak_ptr<CeService> ceService = nfcService->GetCeService();
    ceService.lock()->SetHceInfo(ElementName("", "f", "a", ""), std::vector<std::string> {"aid"});
    bool res = ceService.lock()->StopHce(ElementName("", "x", "y", ""), 0);
    ASSERT_TRUE(res == false);
}
}
}
}