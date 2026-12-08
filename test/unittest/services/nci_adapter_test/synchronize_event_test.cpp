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
#include <chrono>
#include <gtest/gtest.h>
#include <thread>

#include "synchronize_event.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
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
 * @tc.name: StartEnd001
 * @tc.desc: Test SynchronizeEvent Start End and wait timeout.
 * @tc.type: FUNC
 */
HWTEST_F(SynchronizeEventTest, StartEnd001, TestSize.Level1)
{
    SynchronizeEvent syncEvent;
    syncEvent.Start();
    bool wait = syncEvent.Wait(10);
    syncEvent.End();
    ASSERT_TRUE(wait == false);
}

/**
 * @tc.name: WaitNotify001
 * @tc.desc: Test SynchronizeEvent Wait returns true after NotifyOne.
 * @tc.type: FUNC
 */
HWTEST_F(SynchronizeEventTest, WaitNotify001, TestSize.Level1)
{
    SynchronizeEvent syncEvent;
    std::thread notifyThread([&syncEvent]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        syncEvent.NotifyOne();
    });
    syncEvent.Start();
    bool wait = syncEvent.Wait(5000);
    syncEvent.End();
    notifyThread.join();
    ASSERT_TRUE(wait == true);
}

/**
 * @tc.name: Wait001
 * @tc.desc: Test SynchronizeEvent Wait with timeout larger than one second.
 * @tc.type: FUNC
 */
HWTEST_F(SynchronizeEventTest, Wait001, TestSize.Level1)
{
    SynchronizeEvent syncEvent;
    syncEvent.Start();
    bool wait = syncEvent.Wait(1500);
    syncEvent.End();
    ASSERT_TRUE(wait == false);
}
}
}
}
