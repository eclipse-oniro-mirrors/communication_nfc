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
#include <gtest/gtest.h>
#include <functional>
#include <memory>

#include "common_timer_errors.h"
#include "timer.h"

#define private public
#include "nfc_timer.h"
#undef private

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;

class NfcTimerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void NfcTimerTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NfcTimerTest." << std::endl;
}

void NfcTimerTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NfcTimerTest." << std::endl;
}

void NfcTimerTest::SetUp()
{
    std::cout << " SetUp NfcTimerTest." << std::endl;
}

void NfcTimerTest::TearDown()
{
    std::cout << " TearDown NfcTimerTest." << std::endl;
}

/**
 * @tc.name: GetInstance001
 * @tc.desc: Test GetInstance returns a valid singleton instance.
 * @tc.type: FUNC
 */
HWTEST_F(NfcTimerTest, GetInstance001, TestSize.Level1)
{
    ASSERT_TRUE(NfcTimer::GetInstance() != nullptr);
}

/**
 * @tc.name: Destructor001
 * @tc.desc: Test destructor with valid timer, hits non-null timer branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcTimerTest, Destructor001, TestSize.Level1)
{
    NfcTimer timer;
    ASSERT_TRUE(timer.timer_ != nullptr);
}

/**
 * @tc.name: Register001
 * @tc.desc: Test Register with valid timer, hits register success branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcTimerTest, Register001, TestSize.Level1)
{
    NfcTimer timer;
    uint32_t timerId = 0;
    timer.Register([]() {}, timerId, 1000);
    ASSERT_TRUE(timerId != 0);
    timer.UnRegister(timerId);
}

/**
 * @tc.name: RegisterTimerNull001
 * @tc.desc: Test Register with null timer, hits null timer branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcTimerTest, RegisterTimerNull001, TestSize.Level1)
{
    NfcTimer timer;
    timer.timer_ = nullptr;
    uint32_t timerId = 123;
    timer.Register([]() {}, timerId, 1000);
    ASSERT_TRUE(timerId == 123);
}

/**
 * @tc.name: UnRegisterZero001
 * @tc.desc: Test UnRegister with zero timer id, hits zero id branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcTimerTest, UnRegisterZero001, TestSize.Level1)
{
    NfcTimer timer;
    timer.UnRegister(0);
    ASSERT_TRUE(timer.timer_ != nullptr);
}

/**
 * @tc.name: UnRegisterNormal001
 * @tc.desc: Test UnRegister with valid id and timer, hits normal unregister branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcTimerTest, UnRegisterNormal001, TestSize.Level1)
{
    NfcTimer timer;
    uint32_t timerId = 0;
    timer.Register([]() {}, timerId, 1000);
    timer.UnRegister(timerId);
    ASSERT_TRUE(timerId != 0);
}

/**
 * @tc.name: UnRegisterTimerNull001
 * @tc.desc: Test UnRegister with non-zero id and null timer, hits null timer branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcTimerTest, UnRegisterTimerNull001, TestSize.Level1)
{
    NfcTimer timer;
    timer.timer_ = nullptr;
    timer.UnRegister(10);
    ASSERT_TRUE(timer.timer_ == nullptr);
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
