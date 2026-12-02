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
#include <thread>

#include "iremote_object.h"
#include "nfc_sa_client.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;

class NfcSaClientTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void NfcSaClientTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NfcSaClientTest." << std::endl;
}

void NfcSaClientTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NfcSaClientTest." << std::endl;
}

void NfcSaClientTest::SetUp()
{
    std::cout << " SetUp NfcSaClientTest." << std::endl;
}

void NfcSaClientTest::TearDown()
{
    std::cout << " TearDown NfcSaClientTest." << std::endl;
}

/**
 * @tc.name: GetInstance001
 * @tc.desc: Test NfcSaClient GetInstance returns a stable singleton.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaClientTest, GetInstance001, TestSize.Level1)
{
    NfcSaClient &client = NfcSaClient::GetInstance();
    ASSERT_TRUE(&client == &NfcSaClient::GetInstance());
}

/**
 * @tc.name: LoadSystemAbilitySuccess001
 * @tc.desc: Test LoadSystemAbilitySuccess sets loadState_ true.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaClientTest, LoadSystemAbilitySuccess001, TestSize.Level1)
{
    NfcSaClient &client = NfcSaClient::GetInstance();
    sptr<IRemoteObject> remoteObject = nullptr;
    client.LoadSystemAbilitySuccess(remoteObject);
    ASSERT_TRUE(client.loadState_);
}

/**
 * @tc.name: LoadSystemAbilityFail001
 * @tc.desc: Test LoadSystemAbilityFail sets loadState_ false.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaClientTest, LoadSystemAbilityFail001, TestSize.Level1)
{
    NfcSaClient &client = NfcSaClient::GetInstance();
    client.loadState_ = true;
    client.LoadSystemAbilityFail();
    ASSERT_FALSE(client.loadState_);
}

/**
 * @tc.name: InitLoadState001
 * @tc.desc: Test InitLoadState resets loadState_ to false.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaClientTest, InitLoadState001, TestSize.Level1)
{
    NfcSaClient &client = NfcSaClient::GetInstance();
    client.loadState_ = true;
    client.InitLoadState();
    ASSERT_FALSE(client.loadState_);
}

/**
 * @tc.name: WaitLoadStateChange001
 * @tc.desc: Test WaitLoadStateChange returns true when load state becomes ready.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaClientTest, WaitLoadStateChange001, TestSize.Level1)
{
    NfcSaClient &client = NfcSaClient::GetInstance();
    sptr<IRemoteObject> remoteObject = nullptr;
    client.LoadSystemAbilitySuccess(remoteObject);
    ASSERT_TRUE(client.WaitLoadStateChange(0));
}

/**
 * @tc.name: OnLoadSystemAbilitySuccess001
 * @tc.desc: Test NfcSaLoadCallback OnLoadSystemAbilitySuccess updates load state.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaClientTest, OnLoadSystemAbilitySuccess001, TestSize.Level1)
{
    sptr<NfcSaLoadCallback> callback = new NfcSaLoadCallback();
    sptr<IRemoteObject> remoteObject = nullptr;
    callback->OnLoadSystemAbilitySuccess(0, remoteObject);
    ASSERT_TRUE(NfcSaClient::GetInstance().loadState_);
}

/**
 * @tc.name: OnLoadSystemAbilityFail001
 * @tc.desc: Test NfcSaLoadCallback OnLoadSystemAbilityFail updates load state.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaClientTest, OnLoadSystemAbilityFail001, TestSize.Level1)
{
    sptr<NfcSaLoadCallback> callback = new NfcSaLoadCallback();
    NfcSaClient::GetInstance().loadState_ = true;
    callback->OnLoadSystemAbilityFail(0);
    ASSERT_FALSE(NfcSaClient::GetInstance().loadState_);
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
