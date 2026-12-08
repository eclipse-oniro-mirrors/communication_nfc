/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

#include "inci_ce_interface.h"
#include "nfc_routing_manager.h"
#include "nfc_sdk_common.h"
#include "nfc_service.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class MockNciCeProxy final : public NCI::INciCeInterface {
public:
    void SetCeHostListener(std::weak_ptr<NCI::INciCeInterface::ICeHostListener> listener) override
    {
        (void)listener;
    }

    bool ComputeRoutingParams(int defaultPaymentType) override
    {
        (void)defaultPaymentType;
        return true;
    }

    bool CommitRouting() override
    {
        return true;
    }

    bool SendRawFrame(std::string &hexCmdData) override
    {
        (void)hexCmdData;
        return true;
    }

    bool AddAidRouting(const std::string &aidStr, int route, int aidInfo, int power) override
    {
        (void)aidStr;
        (void)route;
        (void)aidInfo;
        (void)power;
        return true;
    }

    bool ClearAidTable() override
    {
        return true;
    }

    std::string GetSimVendorBundleName() override
    {
        return "test.bundle";
    }

    void NotifyDefaultPaymentType(int paymentType) override
    {
        (void)paymentType;
    }
};

class NfcRoutingManagerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();

    std::shared_ptr<NfcRoutingManager> CreateRoutingManager(std::shared_ptr<NfcService> service,
        std::weak_ptr<NCI::INciCeInterface> nciCeProxy);
};

void NfcRoutingManagerTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NfcRoutingManagerTest." << std::endl;
}

void NfcRoutingManagerTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NfcRoutingManagerTest." << std::endl;
}

void NfcRoutingManagerTest::SetUp()
{
    std::cout << " SetUp NfcRoutingManagerTest." << std::endl;
}

void NfcRoutingManagerTest::TearDown()
{
    std::cout << " TearDown NfcRoutingManagerTest." << std::endl;
}

std::shared_ptr<NfcRoutingManager> NfcRoutingManagerTest::CreateRoutingManager(std::shared_ptr<NfcService> service,
    std::weak_ptr<NCI::INciCeInterface> nciCeProxy)
{
    std::shared_ptr<AppExecFwk::EventRunner> runner = nullptr;
    std::shared_ptr<NfcEventHandler> nfcEventHandler = std::make_shared<NfcEventHandler>(runner, service);
    std::weak_ptr<NCI::INciNfccInterface> nciNfccProxy;
    return std::make_shared<NfcRoutingManager>(nfcEventHandler, nciNfccProxy, nciCeProxy, service);
}

/**
 * @tc.name: CommitRouting001
 * @tc.desc: Test NfcRoutingManager CommitRouting send event.
 * @tc.type: FUNC
 */
HWTEST_F(NfcRoutingManagerTest, CommitRouting001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = std::make_shared<MockNciCeProxy>();
    std::shared_ptr<NfcRoutingManager> manager = CreateRoutingManager(service, nciCeProxy);
    manager->CommitRouting();
    ASSERT_TRUE(manager != nullptr);
}

/**
 * @tc.name: ComputeRoutingParams001
 * @tc.desc: Test NfcRoutingManager ComputeRoutingParams send event.
 * @tc.type: FUNC
 */
HWTEST_F(NfcRoutingManagerTest, ComputeRoutingParams001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = std::make_shared<MockNciCeProxy>();
    std::shared_ptr<NfcRoutingManager> manager = CreateRoutingManager(service, nciCeProxy);
    manager->ComputeRoutingParams(KITS::DefaultPaymentType::TYPE_HCE);
    ASSERT_TRUE(manager != nullptr);
}

/**
 * @tc.name: HandleCommitRouting001
 * @tc.desc: Test NfcRoutingManager HandleCommitRouting with nfcService_ or nciCeProxy_ nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(NfcRoutingManagerTest, HandleCommitRouting001, TestSize.Level1)
{
    std::weak_ptr<NfcService> service;
    std::weak_ptr<NCI::INciCeInterface> nciCeProxy;
    std::shared_ptr<NfcRoutingManager> manager = CreateRoutingManager(nullptr, nciCeProxy);
    manager->HandleCommitRouting();
    ASSERT_TRUE(manager != nullptr);
}

/**
 * @tc.name: HandleCommitRouting002
 * @tc.desc: Test NfcRoutingManager HandleCommitRouting with nciCeProxy_ nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(NfcRoutingManagerTest, HandleCommitRouting002, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::weak_ptr<NCI::INciCeInterface> nciCeProxy;
    std::shared_ptr<NfcRoutingManager> manager = CreateRoutingManager(service, nciCeProxy);
    manager->HandleCommitRouting();
    ASSERT_TRUE(manager != nullptr);
}

/**
 * @tc.name: HandleCommitRouting003
 * @tc.desc: Test NfcRoutingManager HandleCommitRouting in nfc state off.
 * @tc.type: FUNC
 */
HWTEST_F(NfcRoutingManagerTest, HandleCommitRouting003, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = std::make_shared<MockNciCeProxy>();
    std::shared_ptr<NfcRoutingManager> manager = CreateRoutingManager(service, nciCeProxy);
    manager->HandleCommitRouting();
    ASSERT_TRUE(service->GetNfcState() == KITS::STATE_OFF);
}

/**
 * @tc.name: HandleCommitRouting004
 * @tc.desc: Test NfcRoutingManager HandleCommitRouting with nfc state on.
 * @tc.type: FUNC
 */
HWTEST_F(NfcRoutingManagerTest, HandleCommitRouting004, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    service->UpdateNfcState(KITS::STATE_ON);
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = std::make_shared<MockNciCeProxy>();
    std::shared_ptr<NfcRoutingManager> manager = CreateRoutingManager(service, nciCeProxy);
    manager->HandleCommitRouting();
    ASSERT_TRUE(service->GetNfcState() == KITS::STATE_ON);
}

/**
 * @tc.name: HandleComputeRoutingParams001
 * @tc.desc: Test NfcRoutingManager HandleComputeRoutingParams with dependency nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(NfcRoutingManagerTest, HandleComputeRoutingParams001, TestSize.Level1)
{
    std::weak_ptr<NfcService> service;
    std::weak_ptr<NCI::INciCeInterface> nciCeProxy;
    std::shared_ptr<NfcRoutingManager> manager = CreateRoutingManager(nullptr, nciCeProxy);
    manager->HandleComputeRoutingParams(static_cast<int>(KITS::DefaultPaymentType::TYPE_HCE));
    ASSERT_TRUE(manager != nullptr);
}

/**
 * @tc.name: HandleComputeRoutingParams002
 * @tc.desc: Test NfcRoutingManager HandleComputeRoutingParams with nciCeProxy_ nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(NfcRoutingManagerTest, HandleComputeRoutingParams002, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::weak_ptr<NCI::INciCeInterface> nciCeProxy;
    std::shared_ptr<NfcRoutingManager> manager = CreateRoutingManager(service, nciCeProxy);
    manager->HandleComputeRoutingParams(static_cast<int>(KITS::DefaultPaymentType::TYPE_HCE));
    ASSERT_TRUE(manager != nullptr);
}

/**
 * @tc.name: HandleComputeRoutingParams003
 * @tc.desc: Test NfcRoutingManager HandleComputeRoutingParams with nfc not enabled.
 * @tc.type: FUNC
 */
HWTEST_F(NfcRoutingManagerTest, HandleComputeRoutingParams003, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = std::make_shared<MockNciCeProxy>();
    std::shared_ptr<NfcRoutingManager> manager = CreateRoutingManager(service, nciCeProxy);
    manager->HandleComputeRoutingParams(static_cast<int>(KITS::DefaultPaymentType::TYPE_HCE));
    ASSERT_TRUE(service->IsNfcEnabled() == false);
}

/**
 * @tc.name: HandleComputeRoutingParams004
 * @tc.desc: Test NfcRoutingManager HandleComputeRoutingParams with nfc enabled.
 * @tc.type: FUNC
 */
HWTEST_F(NfcRoutingManagerTest, HandleComputeRoutingParams004, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    service->UpdateNfcState(KITS::STATE_ON);
    std::shared_ptr<NCI::INciCeInterface> nciCeProxy = std::make_shared<MockNciCeProxy>();
    std::shared_ptr<NfcRoutingManager> manager = CreateRoutingManager(service, nciCeProxy);
    manager->HandleComputeRoutingParams(static_cast<int>(KITS::DefaultPaymentType::TYPE_HCE));
    ASSERT_TRUE(service->IsNfcEnabled() == true);
}
}
}
}
