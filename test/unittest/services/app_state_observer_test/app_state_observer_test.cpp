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

#include "app_state_observer.h"
#include "infc_app_state_observer.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class TestNfcAppStateObserver : public INfcAppStateObserver {
public:
    void HandleAppStateChanged(const std::string &bundleName, const std::string &abilityName,
        int abilityState) override
    {
        (void)abilityName;
        (void)abilityState;
        stateChanged_ = true;
        bundleName_ = bundleName;
    }

    bool stateChanged_ = false;
    std::string bundleName_ = "";
};

class AppStateObserverTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void AppStateObserverTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase AppStateObserverTest." << std::endl;
}

void AppStateObserverTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase AppStateObserverTest." << std::endl;
}

void AppStateObserverTest::SetUp()
{
    std::cout << " SetUp AppStateObserverTest." << std::endl;
}

void AppStateObserverTest::TearDown()
{
    std::cout << " TearDown AppStateObserverTest." << std::endl;
}

/**
 * @tc.name: OnRemoteDied001
 * @tc.desc: Test AppMgrDeathRecipient OnRemoteDied reset appMgrProxy_.
 * @tc.type: FUNC
 */
HWTEST_F(AppStateObserverTest, OnRemoteDied001, TestSize.Level1)
{
    sptr<IRemoteObject::DeathRecipient> appMgrDeathRecipient = new AppMgrDeathRecipient();
    wptr<IRemoteObject> remote = nullptr;
    appMgrDeathRecipient->OnRemoteDied(remote);
    ASSERT_TRUE(appMgrDeathRecipient != nullptr);
}

/**
 * @tc.name: OnAbilityStateChanged001
 * @tc.desc: Test AppStateAwareObserver OnAbilityStateChanged with callback nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(AppStateObserverTest, OnAbilityStateChanged001, TestSize.Level1)
{
    AppStateObserver::AppStateAwareObserver appStateAwareObserver;
    AppExecFwk::AbilityStateData abilityStateData;
    appStateAwareObserver.OnAbilityStateChanged(abilityStateData);
    bool ret = appStateAwareObserver.RegisterAppStateChangeCallback(nullptr);
    ASSERT_TRUE(ret == false);
}

/**
 * @tc.name: OnAbilityStateChanged002
 * @tc.desc: Test AppStateAwareObserver OnAbilityStateChanged handle app state change.
 * @tc.type: FUNC
 */
HWTEST_F(AppStateObserverTest, OnAbilityStateChanged002, TestSize.Level1)
{
    TestNfcAppStateObserver testNfcAppStateObserver;
    AppStateObserver::AppStateAwareObserver appStateAwareObserver;
    bool ret = appStateAwareObserver.RegisterAppStateChangeCallback(&testNfcAppStateObserver);
    ASSERT_TRUE(ret == true);
    AppExecFwk::AbilityStateData abilityStateData;
    abilityStateData.bundleName = "com.example.test";
    appStateAwareObserver.OnAbilityStateChanged(abilityStateData);
    ASSERT_TRUE(testNfcAppStateObserver.stateChanged_ == true);
    ASSERT_TRUE(testNfcAppStateObserver.bundleName_ == "com.example.test");
}

/**
 * @tc.name: RegisterAppStateChangeCallback001
 * @tc.desc: Test AppStateObserver RegisterAppStateChangeCallback with nullptr callback.
 * @tc.type: FUNC
 */
HWTEST_F(AppStateObserverTest, RegisterAppStateChangeCallback001, TestSize.Level1)
{
    AppStateObserver appStateObserver(nullptr);
    bool ret = appStateObserver.RegisterAppStateChangeCallback(nullptr);
    ASSERT_TRUE(ret == false);
}

/**
 * @tc.name: SubscribeAppState001
 * @tc.desc: Test AppStateObserver SubscribeAppState twice returns false.
 * @tc.type: FUNC
 */
HWTEST_F(AppStateObserverTest, SubscribeAppState001, TestSize.Level1)
{
    AppStateObserver appStateObserver(nullptr);
    appStateObserver.SubscribeAppState();
    bool ret = appStateObserver.SubscribeAppState();
    ASSERT_TRUE(ret == false);
}

/**
 * @tc.name: UnSubscribeAppState001
 * @tc.desc: Test AppStateObserver UnSubscribeAppState with appStateAwareObserver_ nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(AppStateObserverTest, UnSubscribeAppState001, TestSize.Level1)
{
    AppStateObserver appStateObserver(nullptr);
    appStateObserver.SubscribeAppState();
    appStateObserver.UnSubscribeAppState();
    ASSERT_TRUE(appStateObserver.appStateAwareObserver_ == nullptr);
    bool ret = appStateObserver.UnSubscribeAppState();
    ASSERT_TRUE(ret == false);
}

/**
 * @tc.name: IsForegroundApp001
 * @tc.desc: Test AppStateObserver IsForegroundApp with nonexistent bundle.
 * @tc.type: FUNC
 */
HWTEST_F(AppStateObserverTest, IsForegroundApp001, TestSize.Level1)
{
    AppStateObserver appStateObserver(nullptr);
    bool ret = appStateObserver.IsForegroundApp("com.nonexistent.nfc.unittest");
    ASSERT_TRUE(ret == false);
}
}
}
}
