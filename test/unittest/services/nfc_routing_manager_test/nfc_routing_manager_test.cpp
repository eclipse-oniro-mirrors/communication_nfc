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

#include <gtest/gtest.h>
#include <memory>
#include <string>
#include <vector>

#include "inci_ce_interface.h"
#include "inci_nfcc_interface.h"
#include "nfc_event_handler.h"
#include "nfc_polling_manager.h"
#include "nfc_polling_params.h"
#include "nfc_routing_manager.h"
#include "nfc_sdk_common.h"
#include "nfc_service.h"
#include "want.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;

class MockNciCeInterface : public NCI::INciCeInterface {
public:
    void SetCeHostListener(std::weak_ptr<ICeHostListener> listener) override
    {
        (void)listener;
    }

    bool ComputeRoutingParams(int defaultPaymentType) override
    {
        (void)defaultPaymentType;
        computeRoutingParamsCalled_ = true;
        return true;
    }

    bool CommitRouting() override
    {
        commitRoutingCalled_ = true;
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
        return "";
    }

    void NotifyDefaultPaymentType(int paymentType) override
    {
        (void)paymentType;
    }

    bool commitRoutingCalled_ = false;
    bool computeRoutingParamsCalled_ = false;
};

class MockNciNfccInterface : public NCI::INciNfccInterface {
public:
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

    void DisableDiscovery() override
    {
    }

    bool SetScreenStatus(uint8_t screenStateMask) override
    {
        (void)screenStateMask;
        return true;
    }

    int GetNciVersion() override
    {
        return 0;
    }

    void Abort() override
    {
    }

    void FactoryReset() override
    {
    }

    void Shutdown() override
    {
    }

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
        (void)value;
        return false;
    }
};

class NfcRoutingManagerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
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

/**
 * @tc.name: HandleCommitRouting001
 * @tc.desc: Test HandleCommitRouting with empty service and ce proxy, hits nullptr early return branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcRoutingManagerTest, HandleCommitRouting001, TestSize.Level1)
{
    NfcRoutingManager routingManager(nullptr, std::weak_ptr<NCI::INciNfccInterface>(),
        std::weak_ptr<NCI::INciCeInterface>(), std::weak_ptr<NfcService>());
    routingManager.HandleCommitRouting();
    ASSERT_TRUE(routingManager.nfcService_.expired());
    ASSERT_TRUE(routingManager.nciCeProxy_.expired());
}

/**
 * @tc.name: HandleCommitRouting002
 * @tc.desc: Test HandleCommitRouting with valid service but empty ce proxy, hits nullptr early return branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcRoutingManagerTest, HandleCommitRouting002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    NfcRoutingManager routingManager(nullptr, std::weak_ptr<NCI::INciNfccInterface>(),
        std::weak_ptr<NCI::INciCeInterface>(), nfcService);
    routingManager.HandleCommitRouting();
    ASSERT_TRUE(routingManager.nciCeProxy_.expired());
}

/**
 * @tc.name: HandleCommitRouting003
 * @tc.desc: Test HandleCommitRouting when nfc state is off, hits state off early return branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcRoutingManagerTest, HandleCommitRouting003, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->nfcState_ = KITS::STATE_OFF;
    std::shared_ptr<MockNciCeInterface> ceProxy = std::make_shared<MockNciCeInterface>();
    NfcRoutingManager routingManager(nullptr, std::weak_ptr<NCI::INciNfccInterface>(),
        std::weak_ptr<NCI::INciCeInterface>(ceProxy), nfcService);
    routingManager.HandleCommitRouting();
    ASSERT_FALSE(ceProxy->commitRoutingCalled_);
}

/**
 * @tc.name: HandleCommitRouting004
 * @tc.desc: Test HandleCommitRouting when polling manager is empty, hits nullptr early return branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcRoutingManagerTest, HandleCommitRouting004, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->nfcState_ = KITS::STATE_ON;
    nfcService->nfcPollingManager_ = nullptr;
    std::shared_ptr<MockNciCeInterface> ceProxy = std::make_shared<MockNciCeInterface>();
    NfcRoutingManager routingManager(nullptr, std::weak_ptr<NCI::INciNfccInterface>(),
        std::weak_ptr<NCI::INciCeInterface>(ceProxy), nfcService);
    routingManager.HandleCommitRouting();
    ASSERT_FALSE(ceProxy->commitRoutingCalled_);
}

/**
 * @tc.name: HandleCommitRouting005
 * @tc.desc: Test HandleCommitRouting when current polling params is empty, hits nullptr early return branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcRoutingManagerTest, HandleCommitRouting005, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->nfcState_ = KITS::STATE_ON;
    std::shared_ptr<NfcPollingManager> pollingManager = std::make_shared<NfcPollingManager>(
        nfcService, std::weak_ptr<NCI::INciNfccInterface>(), std::weak_ptr<NCI::INciTagInterface>());
    pollingManager->currPollingParams_ = nullptr;
    nfcService->nfcPollingManager_ = pollingManager;
    std::shared_ptr<MockNciCeInterface> ceProxy = std::make_shared<MockNciCeInterface>();
    NfcRoutingManager routingManager(nullptr, std::weak_ptr<NCI::INciNfccInterface>(),
        std::weak_ptr<NCI::INciCeInterface>(ceProxy), nfcService);
    routingManager.HandleCommitRouting();
    ASSERT_FALSE(ceProxy->commitRoutingCalled_);
}

/**
 * @tc.name: HandleCommitRouting006
 * @tc.desc: Test HandleCommitRouting with all dependencies valid, hits CommitRouting call branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcRoutingManagerTest, HandleCommitRouting006, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->nfcState_ = KITS::STATE_ON;
    std::shared_ptr<MockNciNfccInterface> nfccProxy = std::make_shared<MockNciNfccInterface>();
    std::shared_ptr<NfcPollingManager> pollingManager = std::make_shared<NfcPollingManager>(
        nfcService, nfccProxy, std::weak_ptr<NCI::INciTagInterface>());
    nfcService->nfcPollingManager_ = pollingManager;
    std::shared_ptr<MockNciCeInterface> ceProxy = std::make_shared<MockNciCeInterface>();
    NfcRoutingManager routingManager(nullptr, nfccProxy, ceProxy, nfcService);
    routingManager.HandleCommitRouting();
    ASSERT_TRUE(ceProxy->commitRoutingCalled_);
}

/**
 * @tc.name: HandleComputeRoutingParams001
 * @tc.desc: Test HandleComputeRoutingParams with empty service, hits nullptr early return branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcRoutingManagerTest, HandleComputeRoutingParams001, TestSize.Level1)
{
    NfcRoutingManager routingManager(nullptr, std::weak_ptr<NCI::INciNfccInterface>(),
        std::weak_ptr<NCI::INciCeInterface>(), std::weak_ptr<NfcService>());
    routingManager.HandleComputeRoutingParams(0);
    ASSERT_TRUE(routingManager.nfcService_.expired());
    ASSERT_TRUE(routingManager.nciCeProxy_.expired());
}

/**
 * @tc.name: HandleComputeRoutingParams002
 * @tc.desc: Test HandleComputeRoutingParams when nfc disabled, hits disabled early return branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcRoutingManagerTest, HandleComputeRoutingParams002, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->nfcState_ = KITS::STATE_OFF;
    std::shared_ptr<MockNciCeInterface> ceProxy = std::make_shared<MockNciCeInterface>();
    NfcRoutingManager routingManager(nullptr, std::weak_ptr<NCI::INciNfccInterface>(),
        std::weak_ptr<NCI::INciCeInterface>(ceProxy), nfcService);
    routingManager.HandleComputeRoutingParams(0);
    ASSERT_FALSE(ceProxy->computeRoutingParamsCalled_);
}

/**
 * @tc.name: HandleComputeRoutingParams003
 * @tc.desc: Test HandleComputeRoutingParams when nfc enabled, hits ComputeRoutingParams call branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcRoutingManagerTest, HandleComputeRoutingParams003, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->nfcState_ = KITS::STATE_ON;
    std::shared_ptr<MockNciNfccInterface> nfccProxy = std::make_shared<MockNciNfccInterface>();
    std::shared_ptr<MockNciCeInterface> ceProxy = std::make_shared<MockNciCeInterface>();
    NfcRoutingManager routingManager(nullptr, nfccProxy, ceProxy, nfcService);
    routingManager.HandleComputeRoutingParams(0);
    ASSERT_TRUE(ceProxy->computeRoutingParamsCalled_);
}

/**
 * @tc.name: HandleCommitRouting007
 * @tc.desc: Test HandleCommitRouting when nfc state is turning off, hits state early return branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcRoutingManagerTest, HandleCommitRouting007, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->nfcState_ = KITS::STATE_TURNING_OFF;
    std::shared_ptr<MockNciCeInterface> ceProxy = std::make_shared<MockNciCeInterface>();
    NfcRoutingManager routingManager(nullptr, std::weak_ptr<NCI::INciNfccInterface>(),
        std::weak_ptr<NCI::INciCeInterface>(ceProxy), nfcService);
    routingManager.HandleCommitRouting();
    ASSERT_FALSE(ceProxy->commitRoutingCalled_);
}

/**
 * @tc.name: HandleComputeRoutingParams004
 * @tc.desc: Test HandleComputeRoutingParams with valid service but empty ce proxy.
 * @tc.type: FUNC
 */
HWTEST_F(NfcRoutingManagerTest, HandleComputeRoutingParams004, TestSize.Level1)
{
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    nfcService->nfcState_ = KITS::STATE_ON;
    NfcRoutingManager routingManager(nullptr, std::weak_ptr<NCI::INciNfccInterface>(),
        std::weak_ptr<NCI::INciCeInterface>(), nfcService);
    routingManager.HandleComputeRoutingParams(0);
    ASSERT_TRUE(routingManager.nciCeProxy_.expired());
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
