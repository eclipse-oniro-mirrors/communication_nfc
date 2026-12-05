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

#include "hce_cmd_death_recipient.h"
#include "hce_session.h"
#include "indef_msg_callback.h"
#include "ndef_msg_callback_stub.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class HceCmdDeathRecipientTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void HceCmdDeathRecipientTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase HceCmdDeathRecipientTest." << std::endl;
}

void HceCmdDeathRecipientTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase HceCmdDeathRecipientTest." << std::endl;
}

void HceCmdDeathRecipientTest::SetUp()
{
    std::cout << " SetUp HceCmdDeathRecipientTest." << std::endl;
}

void HceCmdDeathRecipientTest::TearDown()
{
    std::cout << " TearDown HceCmdDeathRecipientTest." << std::endl;
}

/**
 * @tc.name: OnRemoteDied001
 * @tc.desc: Test HceCmdDeathRecipient OnRemoteDied with hceSession_ nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(HceCmdDeathRecipientTest, OnRemoteDied001, TestSize.Level1)
{
    sptr<HCE::HceSession> hceSession = nullptr;
    Security::AccessToken::AccessTokenID callerToken = 0;
    HceCmdDeathRecipient hceCmdDeathRecipient(hceSession, callerToken);
    wptr<IRemoteObject> remote = nullptr;
    hceCmdDeathRecipient.OnRemoteDied(remote);
    ASSERT_TRUE(hceCmdDeathRecipient.hceSession_ == nullptr);
}

/**
 * @tc.name: OnRemoteDied002
 * @tc.desc: Test HceCmdDeathRecipient OnRemoteDied with valid hceSession.
 * @tc.type: FUNC
 */
HWTEST_F(HceCmdDeathRecipientTest, OnRemoteDied002, TestSize.Level1)
{
    std::shared_ptr<NFC::INfcService> serviceForSession = nullptr;
        sptr<HCE::HceSession> hceSession = sptr<HCE::HceSession>(new HCE::HceSession(serviceForSession));
    Security::AccessToken::AccessTokenID callerToken = 0;
    HceCmdDeathRecipient hceCmdDeathRecipient(hceSession, callerToken);
    sptr<IRemoteObject> remoteObj = sptr<INdefMsgCallback>(new NdefMsgCallbackStub());
    wptr<IRemoteObject> remote = remoteObj;
    hceCmdDeathRecipient.OnRemoteDied(remote);
    ASSERT_TRUE(hceCmdDeathRecipient.hceSession_ != nullptr);
}
}
}
}
