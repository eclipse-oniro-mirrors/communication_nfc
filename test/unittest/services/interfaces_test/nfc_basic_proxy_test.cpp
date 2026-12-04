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
#include <thread>

#include "indef_msg_callback.h"
#include "nfc_basic_proxy.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class NfcBasicProxyTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void NfcBasicProxyTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NfcBasicProxyTest." << std::endl;
}

void NfcBasicProxyTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NfcBasicProxyTest." << std::endl;
}

void NfcBasicProxyTest::SetUp()
{
    std::cout << " SetUp NfcBasicProxyTest." << std::endl;
}

void NfcBasicProxyTest::TearDown()
{
    std::cout << " TearDown NfcBasicProxyTest." << std::endl;
}

/**
 * @tc.name: SendRequestExpectReplyStringAndStatusCode001
 * @tc.desc: Test NfcBasicProxy SendRequestExpectReplyStringAndStatusCode keeps empty result.
 * @tc.type: FUNC
 */
HWTEST_F(NfcBasicProxyTest, SendRequestExpectReplyStringAndStatusCode001, TestSize.Level1)
{
    sptr<IRemoteObject> remote = sptr<INdefMsgCallback>(new (std::nothrow) IRemoteStub<INdefMsgCallback>());
    NfcBasicProxy nfcBasicProxy(remote);
    uint32_t cmd = 0;
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    std::string result = "";
    nfcBasicProxy.SendRequestExpectReplyStringAndStatusCode(cmd, data, reply, option, result);
    ASSERT_TRUE(result == "");
}

/**
 * @tc.name: SendRequestExpectReplyIntAndStatusCode001
 * @tc.desc: Test NfcBasicProxy SendRequestExpectReplyIntAndStatusCode keeps default result.
 * @tc.type: FUNC
 */
HWTEST_F(NfcBasicProxyTest, SendRequestExpectReplyIntAndStatusCode001, TestSize.Level1)
{
    sptr<IRemoteObject> remote = sptr<INdefMsgCallback>(new (std::nothrow) IRemoteStub<INdefMsgCallback>());
    NfcBasicProxy nfcBasicProxy(remote);
    uint32_t cmd = 0;
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    int result = 0;
    nfcBasicProxy.SendRequestExpectReplyIntAndStatusCode(cmd, data, reply, option, result);
    ASSERT_TRUE(result == 0);
}

/**
 * @tc.name: SendRequestExpectReplyBoolAndStatusCode001
 * @tc.desc: Test NfcBasicProxy SendRequestExpectReplyBoolAndStatusCode keeps default result.
 * @tc.type: FUNC
 */
HWTEST_F(NfcBasicProxyTest, SendRequestExpectReplyBoolAndStatusCode001, TestSize.Level1)
{
    sptr<IRemoteObject> remote = sptr<INdefMsgCallback>(new (std::nothrow) IRemoteStub<INdefMsgCallback>());
    NfcBasicProxy nfcBasicProxy(remote);
    uint32_t cmd = 0;
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    bool result = false;
    nfcBasicProxy.SendRequestExpectReplyBoolAndStatusCode(cmd, data, reply, option, result);
    ASSERT_TRUE(result == false);
}

/**
 * @tc.name: SendRequestExpectReplyNoneAndStatusCode001
 * @tc.desc: Test NfcBasicProxy SendRequestExpectReplyNoneAndStatusCode returns error code.
 * @tc.type: FUNC
 */
HWTEST_F(NfcBasicProxyTest, SendRequestExpectReplyNoneAndStatusCode001, TestSize.Level1)
{
    sptr<IRemoteObject> remote = sptr<INdefMsgCallback>(new (std::nothrow) IRemoteStub<INdefMsgCallback>());
    NfcBasicProxy nfcBasicProxy(remote);
    uint32_t cmd = 0;
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    int ret = nfcBasicProxy.SendRequestExpectReplyNoneAndStatusCode(cmd, data, reply, option);
    ASSERT_TRUE(ret != ERR_NONE);
}

/**
 * @tc.name: SendRequestExpectReplyInt001
 * @tc.desc: Test NfcBasicProxy SendRequestExpectReplyInt keeps default result.
 * @tc.type: FUNC
 */
HWTEST_F(NfcBasicProxyTest, SendRequestExpectReplyInt001, TestSize.Level1)
{
    sptr<IRemoteObject> remote = sptr<INdefMsgCallback>(new (std::nothrow) IRemoteStub<INdefMsgCallback>());
    NfcBasicProxy nfcBasicProxy(remote);
    uint32_t cmd = 0;
    MessageParcel data;
    MessageOption option;
    int result = 0;
    nfcBasicProxy.SendRequestExpectReplyInt(cmd, data, option, result);
    ASSERT_TRUE(result == 0);
}

/**
 * @tc.name: SendRequestExpectReplyBool001
 * @tc.desc: Test NfcBasicProxy SendRequestExpectReplyBool keeps default result.
 * @tc.type: FUNC
 */
HWTEST_F(NfcBasicProxyTest, SendRequestExpectReplyBool001, TestSize.Level1)
{
    sptr<IRemoteObject> remote = sptr<INdefMsgCallback>(new (std::nothrow) IRemoteStub<INdefMsgCallback>());
    NfcBasicProxy nfcBasicProxy(remote);
    uint32_t cmd = 0;
    MessageParcel data;
    MessageOption option;
    bool result = false;
    nfcBasicProxy.SendRequestExpectReplyBool(cmd, data, option, result);
    ASSERT_TRUE(result == false);
}

/**
 * @tc.name: SendRequestExpectReplyNone001
 * @tc.desc: Test NfcBasicProxy SendRequestExpectReplyNone returns error code.
 * @tc.type: FUNC
 */
HWTEST_F(NfcBasicProxyTest, SendRequestExpectReplyNone001, TestSize.Level1)
{
    sptr<IRemoteObject> remote = sptr<INdefMsgCallback>(new (std::nothrow) IRemoteStub<INdefMsgCallback>());
    NfcBasicProxy nfcBasicProxy(remote);
    uint32_t cmd = 0;
    MessageParcel data;
    MessageOption option;
    int ret = nfcBasicProxy.SendRequestExpectReplyNone(cmd, data, option);
    ASSERT_TRUE(ret != ERR_NONE);
}
}
}
}
