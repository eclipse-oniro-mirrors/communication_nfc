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
#include <chrono>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <string>
#include <thread>

#include "inci_nfcc_interface.h"

#define private public
#include "utils/nfc_watch_dog.h"
#undef private

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;

class MockNciNfccInterface : public NCI::INciNfccInterface {
public:
    MockNciNfccInterface() = default;
    ~MockNciNfccInterface() override = default;

    bool Initialize() override
    {
        return true;
    }
    bool Deinitialize() override
    {
        return true;
    }
    void EnableDiscovery(uint16_t, bool, bool, bool) override
    {
    }
    void DisableDiscovery() override
    {
    }
    bool SetScreenStatus(uint8_t) override
    {
        return true;
    }
    int GetNciVersion() override
    {
        return 0;
    }
    void Abort() override
    {
        abortCount_++;
    }
    void FactoryReset() override
    {
    }
    void Shutdown() override
    {
    }
    void NotifyMessageToVendor(int, const std::string&) override
    {
    }
    void UpdateWantExtInfoByVendor(AAFwk::Want&, const std::string&) override
    {
    }
    bool QueryVendorConfig(int, std::string&) override
    {
        return false;
    }

public:
    int abortCount_ = 0;
};

class NfcWatchDogTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void NfcWatchDogTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NfcWatchDogTest." << std::endl;
}

void NfcWatchDogTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NfcWatchDogTest." << std::endl;
}

void NfcWatchDogTest::SetUp()
{
    std::cout << " SetUp NfcWatchDogTest." << std::endl;
}

void NfcWatchDogTest::TearDown()
{
    std::cout << " TearDown NfcWatchDogTest." << std::endl;
}

/**
 * @tc.name: DestructorNoRun001
 * @tc.desc: Test destructor when thread was never started, hits null thread branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcWatchDogTest, DestructorNoRun001, TestSize.Level1)
{
    std::weak_ptr<NCI::INciNfccInterface> proxy;
    NfcWatchDog dog("NoRun", 1, proxy);
    ASSERT_TRUE(dog.thread_ == nullptr);
}

/**
 * @tc.name: DestructorWithRun001
 * @tc.desc: Test destructor when thread is running, hits joinable thread branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcWatchDogTest, DestructorWithRun001, TestSize.Level1)
{
    std::weak_ptr<NCI::INciNfccInterface> proxy;
    NfcWatchDog dog("NoRun", 5, proxy);
    dog.Run();
    ASSERT_TRUE(dog.thread_ != nullptr);
    ASSERT_TRUE(dog.thread_->joinable());
}

/**
 * @tc.name: MainLoopCanceled001
 * @tc.desc: Test MainLoop when canceled before wait, hits canceled branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcWatchDogTest, MainLoopCanceled001, TestSize.Level1)
{
    std::weak_ptr<NCI::INciNfccInterface> proxy;
    NfcWatchDog dog("Canceled", 1000, proxy);
    dog.Cancel();
    dog.MainLoop();
    ASSERT_TRUE(dog.canceled_);
}

/**
 * @tc.name: MainLoopExpiredProxy001
 * @tc.desc: Test MainLoop timeout with expired nfcc proxy, hits null proxy branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcWatchDogTest, MainLoopExpiredProxy001, TestSize.Level1)
{
    std::weak_ptr<NCI::INciNfccInterface> proxy;
    NfcWatchDog dog("DoTurnOn", 1, proxy);
    dog.MainLoop();
    ASSERT_TRUE(dog.nciNfccProxy_.expired());
}

/**
 * @tc.name: MainLoopDoTurnOn001
 * @tc.desc: Test MainLoop timeout with DoTurnOn thread name, hits DoTurnOn branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcWatchDogTest, MainLoopDoTurnOn001, TestSize.Level1)
{
    auto mock = std::make_shared<MockNciNfccInterface>();
    std::weak_ptr<NCI::INciNfccInterface> proxy = mock;
    NfcWatchDog dog("DoTurnOn", 1, proxy);
    dog.MainLoop();
    ASSERT_TRUE(mock->abortCount_ == 1);
}

/**
 * @tc.name: MainLoopDoTurnOff001
 * @tc.desc: Test MainLoop timeout with DoTurnOff thread name, hits DoTurnOff branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcWatchDogTest, MainLoopDoTurnOff001, TestSize.Level1)
{
    auto mock = std::make_shared<MockNciNfccInterface>();
    std::weak_ptr<NCI::INciNfccInterface> proxy = mock;
    NfcWatchDog dog("DoTurnOff", 1, proxy);
    dog.MainLoop();
    ASSERT_TRUE(mock->abortCount_ == 1);
}

/**
 * @tc.name: MainLoopNfcProcessEvent001
 * @tc.desc: Test MainLoop timeout with nfcProcessEvent thread name, hits event handler branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcWatchDogTest, MainLoopNfcProcessEvent001, TestSize.Level1)
{
    auto mock = std::make_shared<MockNciNfccInterface>();
    std::weak_ptr<NCI::INciNfccInterface> proxy = mock;
    NfcWatchDog dog("nfcProcessEvent", 1, proxy);
    dog.MainLoop();
    ASSERT_TRUE(mock->abortCount_ == 1);
}

/**
 * @tc.name: MainLoopOther001
 * @tc.desc: Test MainLoop timeout with other thread name, hits general branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcWatchDogTest, MainLoopOther001, TestSize.Level1)
{
    auto mock = std::make_shared<MockNciNfccInterface>();
    std::weak_ptr<NCI::INciNfccInterface> proxy = mock;
    NfcWatchDog dog("OtherThread", 1, proxy);
    dog.MainLoop();
    ASSERT_TRUE(mock->abortCount_ == 1);
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
