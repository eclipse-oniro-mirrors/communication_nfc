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

#include "nfc_sa_manager.h"
#include "nfc_service.h"
#include "system_ability_definition.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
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
 * @tc.desc: Test NfcSaManager QueryServiceState default state.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaManagerTest, QueryServiceState001, TestSize.Level1)
{
    ServiceRunningState state = DelayedSingleton<NfcSaManager>::GetInstance()->QueryServiceState();
    ASSERT_TRUE(state == ServiceRunningState::STATE_NOT_START);
}

/**
 * @tc.name: SetPriority001
 * @tc.desc: Test NfcSaManager SetPriority.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaManagerTest, SetPriority001, TestSize.Level1)
{
    DelayedSingleton<NfcSaManager>::GetInstance()->SetPriority();
    ServiceRunningState state = DelayedSingleton<NfcSaManager>::GetInstance()->QueryServiceState();
    ASSERT_TRUE(state == ServiceRunningState::STATE_NOT_START);
}

/**
 * @tc.name: OnStop001
 * @tc.desc: Test NfcSaManager OnStop reset state and register flag.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaManagerTest, OnStop001, TestSize.Level1)
{
    DelayedSingleton<NfcSaManager>::GetInstance()->OnStop();
    ASSERT_TRUE(DelayedSingleton<NfcSaManager>::GetInstance()->registerToService_ == false);
    ServiceRunningState state = DelayedSingleton<NfcSaManager>::GetInstance()->QueryServiceState();
    ASSERT_TRUE(state == ServiceRunningState::STATE_NOT_START);
}

/**
 * @tc.name: OnAddSystemAbility001
 * @tc.desc: Test NfcSaManager OnAddSystemAbility with id not COMMON_EVENT_SERVICE_ID.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaManagerTest, OnAddSystemAbility001, TestSize.Level1)
{
    DelayedSingleton<NfcSaManager>::GetInstance()->OnAddSystemAbility(COMMON_EVENT_SERVICE_ID + 1, "testDevice");
    ASSERT_TRUE(DelayedSingleton<NfcSaManager>::GetInstance()->nfcService_ == nullptr);
}

/**
 * @tc.name: OnAddSystemAbility002
 * @tc.desc: Test NfcSaManager OnAddSystemAbility with nfcService_ nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaManagerTest, OnAddSystemAbility002, TestSize.Level1)
{
    DelayedSingleton<NfcSaManager>::GetInstance()->OnAddSystemAbility(COMMON_EVENT_SERVICE_ID, "testDevice");
    ASSERT_TRUE(DelayedSingleton<NfcSaManager>::GetInstance()->nfcService_ == nullptr);
}

/**
 * @tc.name: OnAddSystemAbility003
 * @tc.desc: Test NfcSaManager OnAddSystemAbility with eventHandler_ nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaManagerTest, OnAddSystemAbility003, TestSize.Level1)
{
    DelayedSingleton<NfcSaManager>::GetInstance()->nfcService_ = std::make_shared<NfcService>();
    DelayedSingleton<NfcSaManager>::GetInstance()->OnAddSystemAbility(COMMON_EVENT_SERVICE_ID, "testDevice");
    ASSERT_TRUE(DelayedSingleton<NfcSaManager>::GetInstance()->nfcService_->eventHandler_ == nullptr);
}

/**
 * @tc.name: OnAddSystemAbility004
 * @tc.desc: Test NfcSaManager OnAddSystemAbility resubscribe common event.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaManagerTest, OnAddSystemAbility004, TestSize.Level1)
{
    DelayedSingleton<NfcSaManager>::GetInstance()->nfcService_->Initialize();
    DelayedSingleton<NfcSaManager>::GetInstance()->OnAddSystemAbility(COMMON_EVENT_SERVICE_ID, "testDevice");
    ASSERT_TRUE(DelayedSingleton<NfcSaManager>::GetInstance()->nfcService_->eventHandler_ != nullptr);
}
}
}
}
