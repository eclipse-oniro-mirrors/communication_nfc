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
#include <string>

#include "app_mgr_constants.h"
#include "infc_app_state_observer.h"
#include "utils/app_state_observer.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;

namespace {
const int TEST_ABILITY_STATE = 1;
} // namespace

class NfcAppStateObserverCallback : public INfcAppStateObserver {
public:
    void HandleAppStateChanged(const std::string &bundleName, const std::string &abilityName,
                               int abilityState) override
    {
        (void)bundleName;
        (void)abilityName;
        (void)abilityState;
        called_ = true;
    }

    bool called_ = false;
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
 * @tc.name: RegisterAppStateChangeCallback001
 * @tc.desc: Test RegisterAppStateChangeCallback with nullptr, hits callback == nullptr branch.
 * @tc.type: FUNC
 */
HWTEST_F(AppStateObserverTest, RegisterAppStateChangeCallback001, TestSize.Level1)
{
    AppStateObserver::AppStateAwareObserver inner;
    ASSERT_FALSE(inner.RegisterAppStateChangeCallback(nullptr));
}

/**
 * @tc.name: RegisterAppStateChangeCallback002
 * @tc.desc: Test RegisterAppStateChangeCallback with valid callback, hits success branch.
 * @tc.type: FUNC
 */
HWTEST_F(AppStateObserverTest, RegisterAppStateChangeCallback002, TestSize.Level1)
{
    AppStateObserver::AppStateAwareObserver inner;
    NfcAppStateObserverCallback callback;
    ASSERT_TRUE(inner.RegisterAppStateChangeCallback(&callback));
}

/**
 * @tc.name: OnAbilityStateChanged001
 * @tc.desc: Test OnAbilityStateChanged with registered callback, hits callback != nullptr branch.
 * @tc.type: FUNC
 */
HWTEST_F(AppStateObserverTest, OnAbilityStateChanged001, TestSize.Level1)
{
    AppStateObserver::AppStateAwareObserver inner;
    NfcAppStateObserverCallback callback;
    inner.RegisterAppStateChangeCallback(&callback);
    AppExecFwk::AbilityStateData abilityStateData;
    abilityStateData.bundleName = "com.test.bundle";
    abilityStateData.abilityName = "TestAbility";
    abilityStateData.abilityState = TEST_ABILITY_STATE;
    inner.OnAbilityStateChanged(abilityStateData);
    ASSERT_TRUE(callback.called_);
}

/**
 * @tc.name: OnAbilityStateChanged002
 * @tc.desc: Test OnAbilityStateChanged with nullptr callback, hits early return branch.
 * @tc.type: FUNC
 */
HWTEST_F(AppStateObserverTest, OnAbilityStateChanged002, TestSize.Level1)
{
    AppStateObserver::AppStateAwareObserver inner;
    inner.nfcAppStateChangeCallback_ = nullptr;
    AppExecFwk::AbilityStateData abilityStateData;
    inner.OnAbilityStateChanged(abilityStateData);
    ASSERT_TRUE(inner.nfcAppStateChangeCallback_ == nullptr);
}

/**
 * @tc.name: OnForegroundApplicationChanged001
 * @tc.desc: Test OnForegroundApplicationChanged empty implementation does not touch callback.
 * @tc.type: FUNC
 */
HWTEST_F(AppStateObserverTest, OnForegroundApplicationChanged001, TestSize.Level1)
{
    AppStateObserver::AppStateAwareObserver inner;
    inner.nfcAppStateChangeCallback_ = nullptr;
    AppExecFwk::AppStateData appStateData;
    inner.OnForegroundApplicationChanged(appStateData);
    ASSERT_TRUE(inner.nfcAppStateChangeCallback_ == nullptr);
}

/**
 * @tc.name: OnProcessDied001
 * @tc.desc: Test OnProcessDied empty implementation does not touch callback.
 * @tc.type: FUNC
 */
HWTEST_F(AppStateObserverTest, OnProcessDied001, TestSize.Level1)
{
    AppStateObserver::AppStateAwareObserver inner;
    inner.nfcAppStateChangeCallback_ = nullptr;
    AppExecFwk::ProcessData processData;
    inner.OnProcessDied(processData);
    ASSERT_TRUE(inner.nfcAppStateChangeCallback_ == nullptr);
}

/**
 * @tc.name: UnSubscribeAppState001
 * @tc.desc: Test UnSubscribeAppState without observer, hits appStateAwareObserver_ == nullptr branch.
 * @tc.type: FUNC
 */
HWTEST_F(AppStateObserverTest, UnSubscribeAppState001, TestSize.Level1)
{
    NfcAppStateObserverCallback callback;
    AppStateObserver observer(&callback);
    observer.appStateAwareObserver_ = nullptr;
    ASSERT_FALSE(observer.UnSubscribeAppState());
}

/**
 * @tc.name: RegisterAppStateChangeCallbackOuter001
 * @tc.desc: Test outer RegisterAppStateChangeCallback without observer, hits nullptr branch.
 * @tc.type: FUNC
 */
HWTEST_F(AppStateObserverTest, RegisterAppStateChangeCallbackOuter001, TestSize.Level1)
{
    NfcAppStateObserverCallback callback;
    AppStateObserver observer(&callback);
    observer.appStateAwareObserver_ = nullptr;
    ASSERT_FALSE(observer.RegisterAppStateChangeCallback(&callback));
}

/**
 * @tc.name: SubscribeAppState001
 * @tc.desc: Test SubscribeAppState when observer already registered, hits registered early return branch.
 * @tc.type: FUNC
 */
HWTEST_F(AppStateObserverTest, SubscribeAppState001, TestSize.Level1)
{
    NfcAppStateObserverCallback callback;
    AppStateObserver observer(&callback);
    observer.appStateAwareObserver_ = new AppStateObserver::AppStateAwareObserver();
    ASSERT_FALSE(observer.SubscribeAppState());
    observer.appStateAwareObserver_ = nullptr;
}

/**
 * @tc.name: UnSubscribeAppState002
 * @tc.desc: Test UnSubscribeAppState with observer registered, hits success branch.
 * @tc.type: FUNC
 */
HWTEST_F(AppStateObserverTest, UnSubscribeAppState002, TestSize.Level1)
{
    NfcAppStateObserverCallback callback;
    AppStateObserver observer(&callback);
    observer.appStateAwareObserver_ = new AppStateObserver::AppStateAwareObserver();
    ASSERT_TRUE(observer.UnSubscribeAppState());
}

/**
 * @tc.name: RegisterAppStateChangeCallbackOuter002
 * @tc.desc: Test outer RegisterAppStateChangeCallback with registered observer and nullptr callback, hits
 *           callback == nullptr branch.
 * @tc.type: FUNC
 */
HWTEST_F(AppStateObserverTest, RegisterAppStateChangeCallbackOuter002, TestSize.Level1)
{
    NfcAppStateObserverCallback callback;
    AppStateObserver observer(&callback);
    observer.appStateAwareObserver_ = new AppStateObserver::AppStateAwareObserver();
    ASSERT_FALSE(observer.RegisterAppStateChangeCallback(nullptr));
    observer.appStateAwareObserver_ = nullptr;
}

/**
 * @tc.name: RegisterAppStateChangeCallbackOuter003
 * @tc.desc: Test outer RegisterAppStateChangeCallback with registered observer and valid callback, hits success
 *           branch.
 * @tc.type: FUNC
 */
HWTEST_F(AppStateObserverTest, RegisterAppStateChangeCallbackOuter003, TestSize.Level1)
{
    NfcAppStateObserverCallback callback;
    AppStateObserver observer(&callback);
    observer.appStateAwareObserver_ = new AppStateObserver::AppStateAwareObserver();
    ASSERT_TRUE(observer.RegisterAppStateChangeCallback(&callback));
    observer.appStateAwareObserver_ = nullptr;
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
