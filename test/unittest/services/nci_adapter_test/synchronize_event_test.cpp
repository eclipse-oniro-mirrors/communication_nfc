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
#include <atomic>
#include <chrono>
#include <thread>

#include "synchronize_event.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;

class SynchronizeEventTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void SynchronizeEventTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase SynchronizeEventTest." << std::endl;
}

void SynchronizeEventTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase SynchronizeEventTest." << std::endl;
}

void SynchronizeEventTest::SetUp()
{
    std::cout << " SetUp SynchronizeEventTest." << std::endl;
}

void SynchronizeEventTest::TearDown()
{
    std::cout << " TearDown SynchronizeEventTest." << std::endl;
}

/**
 * @tc.name: WaitTimeout001
 * @tc.desc: Test SynchronizeEvent Wait timeout returns false.
 * @tc.type: FUNC
 */
HWTEST_F(SynchronizeEventTest, WaitTimeout001, TestSize.Level1)
{
    SynchronizeEvent event;
    event.Start();
    bool ret = event.Wait(1);
    event.End();
    event.NotifyOne();
    ASSERT_FALSE(ret);
}

/**
 * @tc.name: WaitWithTimeoutNotify001
 * @tc.desc: Test SynchronizeEvent timed Wait returns true when notified.
 * @tc.type: FUNC
 */
HWTEST_F(SynchronizeEventTest, WaitWithTimeoutNotify001, TestSize.Level1)
{
    SynchronizeEvent event;
    std::atomic<bool> waited {false};
    std::thread waiter([&event, &waited]() {
        event.Start();
        waited = event.Wait(1999);
        event.End();
    });
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    event.NotifyOne();
    waiter.join();
    ASSERT_TRUE(waited.load());
}

/**
 * @tc.name: WaitUnboundedNotify001
 * @tc.desc: Test SynchronizeEvent unbounded Wait returns when notified.
 * @tc.type: FUNC
 */
HWTEST_F(SynchronizeEventTest, WaitUnboundedNotify001, TestSize.Level1)
{
    SynchronizeEvent event;
    std::atomic<bool> returned {false};
    std::thread waiter([&event, &returned]() {
        event.Start();
        event.Wait();
        returned = true;
        event.End();
    });
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    event.NotifyOne();
    waiter.join();
    ASSERT_TRUE(returned.load());
}

/**
 * @tc.name: WaitSecondBoundary001
 * @tc.desc: Test Wait with millisecond multiple of second skips nanosecond wrap branch.
 * @tc.type: FUNC
 */
HWTEST_F(SynchronizeEventTest, WaitSecondBoundary001, TestSize.Level1)
{
    SynchronizeEvent event;
    event.Start();
    bool waited = event.Wait(1000);
    event.End();
    ASSERT_TRUE(!waited);
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
