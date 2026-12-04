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

#include "indef_msg_callback.h"
#include "nfc_sa_client.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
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
 * @tc.desc: Test NfcSaClient GetInstance return same singleton.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaClientTest, GetInstance001, TestSize.Level1)
{
    NfcSaClient &instance = NfcSaClient::GetInstance();
    NfcSaClient &instance2 = NfcSaClient::GetInstance();
    ASSERT_TRUE(&instance == &instance2);
}

/**
 * @tc.name: CheckNfcSystemAbility001
 * @tc.desc: Test NfcSaClient CheckNfcSystemAbility consistency with LoadNfcSa.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaClientTest, CheckNfcSystemAbility001, TestSize.Level1)
{
    sptr<IRemoteObject> remoteObject = NfcSaClient::GetInstance().LoadNfcSa(KITS::NFC_MANAGER_SYS_ABILITY_ID);
    bool check = NfcSaClient::GetInstance().CheckNfcSystemAbility();
    ASSERT_TRUE(check == (remoteObject != nullptr));
}

/**
 * @tc.name: LoadNfcSa001
 * @tc.desc: Test NfcSaClient LoadNfcSa with invalid system ability id.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaClientTest, LoadNfcSa001, TestSize.Level1)
{
    sptr<IRemoteObject> remoteObject = NfcSaClient::GetInstance().LoadNfcSa(-1);
    ASSERT_TRUE(remoteObject == nullptr);
}

/**
 * @tc.name: LoadNfcSa002
 * @tc.desc: Test NfcSaClient LoadNfcSa with nfc system ability.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaClientTest, LoadNfcSa002, TestSize.Level1)
{
    sptr<IRemoteObject> remoteObject = NfcSaClient::GetInstance().LoadNfcSa(KITS::NFC_MANAGER_SYS_ABILITY_ID);
    ASSERT_TRUE(remoteObject != nullptr);
}

/**
 * @tc.name: InitLoadState001
 * @tc.desc: Test NfcSaClient InitLoadState reset load state.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaClientTest, InitLoadState001, TestSize.Level1)
{
    NfcSaClient &instance = NfcSaClient::GetInstance();
    instance.LoadSystemAbilitySuccess(nullptr);
    instance.InitLoadState();
    ASSERT_TRUE(instance.loadState_ == false);
}

/**
 * @tc.name: LoadSystemAbilitySuccess001
 * @tc.desc: Test NfcSaClient LoadSystemAbilitySuccess set load state.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaClientTest, LoadSystemAbilitySuccess001, TestSize.Level1)
{
    NfcSaClient &instance = NfcSaClient::GetInstance();
    sptr<IRemoteObject> remote = sptr<INdefMsgCallback>(new (std::nothrow) IRemoteStub<INdefMsgCallback>());
    instance.InitLoadState();
    instance.LoadSystemAbilitySuccess(remote);
    ASSERT_TRUE(instance.loadState_ == true);
    ASSERT_TRUE(instance.remoteObject_ == remote);
}

/**
 * @tc.name: LoadSystemAbilityFail001
 * @tc.desc: Test NfcSaClient LoadSystemAbilityFail reset load state.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaClientTest, LoadSystemAbilityFail001, TestSize.Level1)
{
    NfcSaClient &instance = NfcSaClient::GetInstance();
    sptr<IRemoteObject> remote = sptr<INdefMsgCallback>(new (std::nothrow) IRemoteStub<INdefMsgCallback>());
    instance.LoadSystemAbilitySuccess(remote);
    instance.LoadSystemAbilityFail();
    ASSERT_TRUE(instance.loadState_ == false);
}

/**
 * @tc.name: WaitLoadStateChange001
 * @tc.desc: Test NfcSaClient WaitLoadStateChange returns true with load state set.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaClientTest, WaitLoadStateChange001, TestSize.Level1)
{
    NfcSaClient &instance = NfcSaClient::GetInstance();
    sptr<IRemoteObject> remote = sptr<INdefMsgCallback>(new (std::nothrow) IRemoteStub<INdefMsgCallback>());
    instance.InitLoadState();
    instance.LoadSystemAbilitySuccess(remote);
    bool wait = instance.WaitLoadStateChange(KITS::NFC_MANAGER_SYS_ABILITY_ID);
    ASSERT_TRUE(wait == true);
}

/**
 * @tc.name: OnLoadSystemAbilitySuccess001
 * @tc.desc: Test NfcSaLoadCallback OnLoadSystemAbilitySuccess set load state.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaClientTest, OnLoadSystemAbilitySuccess001, TestSize.Level1)
{
    NfcSaLoadCallback nfcSaLoadCallback;
    sptr<IRemoteObject> remote = sptr<INdefMsgCallback>(new (std::nothrow) IRemoteStub<INdefMsgCallback>());
    nfcSaLoadCallback.OnLoadSystemAbilitySuccess(KITS::NFC_MANAGER_SYS_ABILITY_ID, remote);
    ASSERT_TRUE(NfcSaClient::GetInstance().loadState_ == true);
}

/**
 * @tc.name: OnLoadSystemAbilityFail001
 * @tc.desc: Test NfcSaLoadCallback OnLoadSystemAbilityFail reset load state.
 * @tc.type: FUNC
 */
HWTEST_F(NfcSaClientTest, OnLoadSystemAbilityFail001, TestSize.Level1)
{
    NfcSaLoadCallback nfcSaLoadCallback;
    nfcSaLoadCallback.OnLoadSystemAbilityFail(KITS::NFC_MANAGER_SYS_ABILITY_ID);
    ASSERT_TRUE(NfcSaClient::GetInstance().loadState_ == false);
}
}
}
}
