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

#include "nfc_sa_manager.h"
#include "singleton.h"
#include "system_ability_definition.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;

class NfcSaManagerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void NfcSaManagerTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NfcSaManagerTest." << std::endl;
}

void NfcSaManagerTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NfcSaManagerTest." << std::endl;
}

void NfcSaManagerTest::SetUp()
{
    std::cout << " SetUp NfcSaManagerTest." << std::endl;
}

void NfcSaManagerTest::TearDown()
{
    std::cout << " TearDown NfcSaManagerTest." << std::endl;
}

/**
 * @tc.name: QueryServiceState001
 * @tc.desc: Test QueryServiceState returns not started before OnStart.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaManagerTest, QueryServiceState001, TestSize.Level1)
{
    auto saManager = DelayedSingleton<NfcSaManager>::GetInstance();
    ASSERT_TRUE(saManager->QueryServiceState() == ServiceRunningState::STATE_NOT_START);
}

/**
 * @tc.name: OnStop001
 * @tc.desc: Test OnStop resets service state to not started.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaManagerTest, OnStop001, TestSize.Level1)
{
    auto saManager = DelayedSingleton<NfcSaManager>::GetInstance();
    saManager->OnStop();
    ASSERT_TRUE(saManager->QueryServiceState() == ServiceRunningState::STATE_NOT_START);
}

/**
 * @tc.name: OnRemoveSystemAbility001
 * @tc.desc: Test OnRemoveSystemAbility keeps service state unchanged.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaManagerTest, OnRemoveSystemAbility001, TestSize.Level1)
{
    auto saManager = DelayedSingleton<NfcSaManager>::GetInstance();
    saManager->OnRemoveSystemAbility(0, "");
    ASSERT_TRUE(saManager->QueryServiceState() == ServiceRunningState::STATE_NOT_START);
}

/**
 * @tc.name: SetPriority001
 * @tc.desc: Test SetPriority does not change service running state.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaManagerTest, SetPriority001, TestSize.Level1)
{
    auto saManager = DelayedSingleton<NfcSaManager>::GetInstance();
    saManager->SetPriority();
    ASSERT_TRUE(saManager->QueryServiceState() == ServiceRunningState::STATE_NOT_START);
}

/**
 * @tc.name: OnAddSystemAbility001
 * @tc.desc: Test OnAddSystemAbility with non common event service id returns early.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaManagerTest, OnAddSystemAbility001, TestSize.Level1)
{
    auto saManager = DelayedSingleton<NfcSaManager>::GetInstance();
    saManager->OnAddSystemAbility(0, "");
    ASSERT_TRUE(saManager->QueryServiceState() == ServiceRunningState::STATE_NOT_START);
}

/**
 * @tc.name: OnAddSystemAbility002
 * @tc.desc: Test OnAddSystemAbility with common event service id while nfcService_ is nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaManagerTest, OnAddSystemAbility002, TestSize.Level1)
{
    auto saManager = DelayedSingleton<NfcSaManager>::GetInstance();
    ASSERT_TRUE(saManager->nfcService_ == nullptr);
    saManager->OnAddSystemAbility(COMMON_EVENT_SERVICE_ID, "");
    ASSERT_TRUE(saManager->nfcService_ == nullptr);
}

/**
 * @tc.name: OnAddSystemAbility003
 * @tc.desc: Test OnAddSystemAbility while eventHandler_ is nullptr returns early.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaManagerTest, OnAddSystemAbility003, TestSize.Level1)
{
    auto saManager = DelayedSingleton<NfcSaManager>::GetInstance();
    saManager->nfcService_ = std::make_shared<NfcService>();
    ASSERT_TRUE(saManager->nfcService_->eventHandler_ == nullptr);
    saManager->OnAddSystemAbility(COMMON_EVENT_SERVICE_ID, "");
    ASSERT_TRUE(saManager->nfcService_ != nullptr);
}

/**
 * @tc.name: OnAddSystemAbility004
 * @tc.desc: Test OnAddSystemAbility with initialized service resubscribes common events.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaManagerTest, OnAddSystemAbility004, TestSize.Level1)
{
    auto saManager = DelayedSingleton<NfcSaManager>::GetInstance();
    saManager->nfcService_ = std::make_shared<NfcService>();
    saManager->nfcService_->Initialize();
    ASSERT_TRUE(saManager->nfcService_->eventHandler_ != nullptr);
    saManager->OnAddSystemAbility(COMMON_EVENT_SERVICE_ID, "");
    ASSERT_TRUE(saManager->nfcService_->eventHandler_ != nullptr);
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
