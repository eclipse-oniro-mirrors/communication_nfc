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
#include <string>

#include "ipc_object_stub.h"
#include "iremote_object.h"
#include "message_option.h"
#include "message_parcel.h"
#include "nfc_basic_proxy.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;

namespace {
constexpr int32_t SUCCESS_CODE = 0;
constexpr int32_t FAILED_CODE = -1;
constexpr int32_t TEST_INT_VALUE = 10086;
constexpr uint32_t TEST_CMD = 1;
const char* TEST_STRING_VALUE = "testResult";
} // namespace

enum class ReplyType {
    STRING,
    INT,
    BOOL,
};

class NfcBasicProxyTestStub : public IPCObjectStub {
public:
    NfcBasicProxyTestStub(int32_t retCode, ReplyType type)
        : IPCObjectStub(u"nfc.basic.proxy.test"), retCode_(retCode), type_(type) {}

    int OnRemoteRequest(uint32_t code, MessageParcel &data, MessageParcel &reply, MessageOption &option) override
    {
        (void)code;
        (void)data;
        (void)option;
        switch (type_) {
            case ReplyType::STRING:
                reply.WriteString(TEST_STRING_VALUE);
                break;
            case ReplyType::INT:
                reply.WriteInt32(TEST_INT_VALUE);
                break;
            case ReplyType::BOOL:
                reply.WriteBool(true);
                break;
            default:
                break;
        }
        return retCode_;
    }

private:
    int32_t retCode_;
    ReplyType type_;
};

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
 * @tc.desc: Test string reply with SendRequest success, hits ret == SUCCESS.
 * @tc.type: FUNC
 */
HWTEST_F(NfcBasicProxyTest, SendRequestExpectReplyStringAndStatusCode001, TestSize.Level1)
{
    sptr<NfcBasicProxyTestStub> stub = new NfcBasicProxyTestStub(SUCCESS_CODE, ReplyType::STRING);
    NfcBasicProxy proxy(stub);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    std::string result;
    int ret = proxy.SendRequestExpectReplyStringAndStatusCode(TEST_CMD, data, reply, option, result);
    ASSERT_TRUE(ret == SUCCESS_CODE);
    ASSERT_TRUE(result == TEST_STRING_VALUE);
}

/**
 * @tc.name: SendRequestExpectReplyStringAndStatusCode002
 * @tc.desc: Test string reply with SendRequest failed, hits ret != SUCCESS.
 * @tc.type: FUNC
 */
HWTEST_F(NfcBasicProxyTest, SendRequestExpectReplyStringAndStatusCode002, TestSize.Level1)
{
    sptr<NfcBasicProxyTestStub> stub = new NfcBasicProxyTestStub(FAILED_CODE, ReplyType::STRING);
    NfcBasicProxy proxy(stub);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    std::string result;
    int ret = proxy.SendRequestExpectReplyStringAndStatusCode(TEST_CMD, data, reply, option, result);
    ASSERT_TRUE(ret == FAILED_CODE);
    ASSERT_TRUE(result.empty());
}

/**
 * @tc.name: SendRequestExpectReplyIntAndStatusCode001
 * @tc.desc: Test int reply with SendRequest success, hits ret == SUCCESS.
 * @tc.type: FUNC
 */
HWTEST_F(NfcBasicProxyTest, SendRequestExpectReplyIntAndStatusCode001, TestSize.Level1)
{
    sptr<NfcBasicProxyTestStub> stub = new NfcBasicProxyTestStub(SUCCESS_CODE, ReplyType::INT);
    NfcBasicProxy proxy(stub);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    int result = 0;
    int ret = proxy.SendRequestExpectReplyIntAndStatusCode(TEST_CMD, data, reply, option, result);
    ASSERT_TRUE(ret == SUCCESS_CODE);
    ASSERT_TRUE(result == TEST_INT_VALUE);
}

/**
 * @tc.name: SendRequestExpectReplyIntAndStatusCode002
 * @tc.desc: Test int reply with SendRequest failed, hits ret != SUCCESS.
 * @tc.type: FUNC
 */
HWTEST_F(NfcBasicProxyTest, SendRequestExpectReplyIntAndStatusCode002, TestSize.Level1)
{
    sptr<NfcBasicProxyTestStub> stub = new NfcBasicProxyTestStub(FAILED_CODE, ReplyType::INT);
    NfcBasicProxy proxy(stub);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    int result = 0;
    int ret = proxy.SendRequestExpectReplyIntAndStatusCode(TEST_CMD, data, reply, option, result);
    ASSERT_TRUE(ret == FAILED_CODE);
    ASSERT_TRUE(result == 0);
}

/**
 * @tc.name: SendRequestExpectReplyBoolAndStatusCode001
 * @tc.desc: Test bool reply with SendRequest success, hits ret == SUCCESS.
 * @tc.type: FUNC
 */
HWTEST_F(NfcBasicProxyTest, SendRequestExpectReplyBoolAndStatusCode001, TestSize.Level1)
{
    sptr<NfcBasicProxyTestStub> stub = new NfcBasicProxyTestStub(SUCCESS_CODE, ReplyType::BOOL);
    NfcBasicProxy proxy(stub);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    bool result = false;
    int ret = proxy.SendRequestExpectReplyBoolAndStatusCode(TEST_CMD, data, reply, option, result);
    ASSERT_TRUE(ret == SUCCESS_CODE);
    ASSERT_TRUE(result);
}

/**
 * @tc.name: SendRequestExpectReplyBoolAndStatusCode002
 * @tc.desc: Test bool reply with SendRequest failed, hits ret != SUCCESS.
 * @tc.type: FUNC
 */
HWTEST_F(NfcBasicProxyTest, SendRequestExpectReplyBoolAndStatusCode002, TestSize.Level1)
{
    sptr<NfcBasicProxyTestStub> stub = new NfcBasicProxyTestStub(FAILED_CODE, ReplyType::BOOL);
    NfcBasicProxy proxy(stub);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    bool result = false;
    int ret = proxy.SendRequestExpectReplyBoolAndStatusCode(TEST_CMD, data, reply, option, result);
    ASSERT_TRUE(ret == FAILED_CODE);
    ASSERT_FALSE(result);
}

/**
 * @tc.name: SendRequestExpectReplyNoneAndStatusCode001
 * @tc.desc: Test SendRequestExpectReplyNoneAndStatusCode with success code.
 * @tc.type: FUNC
 */
HWTEST_F(NfcBasicProxyTest, SendRequestExpectReplyNoneAndStatusCode001, TestSize.Level1)
{
    sptr<NfcBasicProxyTestStub> stub = new NfcBasicProxyTestStub(SUCCESS_CODE, ReplyType::INT);
    NfcBasicProxy proxy(stub);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    int ret = proxy.SendRequestExpectReplyNoneAndStatusCode(TEST_CMD, data, reply, option);
    ASSERT_TRUE(ret == SUCCESS_CODE);
}

/**
 * @tc.name: SendRequestExpectReplyNoneAndStatusCode002
 * @tc.desc: Test SendRequestExpectReplyNoneAndStatusCode with failed code.
 * @tc.type: FUNC
 */
HWTEST_F(NfcBasicProxyTest, SendRequestExpectReplyNoneAndStatusCode002, TestSize.Level1)
{
    sptr<NfcBasicProxyTestStub> stub = new NfcBasicProxyTestStub(FAILED_CODE, ReplyType::INT);
    NfcBasicProxy proxy(stub);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    int ret = proxy.SendRequestExpectReplyNoneAndStatusCode(TEST_CMD, data, reply, option);
    ASSERT_TRUE(ret == FAILED_CODE);
}

/**
 * @tc.name: SendRequestExpectReplyInt001
 * @tc.desc: Test int reply without status code, hits ret == SUCCESS.
 * @tc.type: FUNC
 */
HWTEST_F(NfcBasicProxyTest, SendRequestExpectReplyInt001, TestSize.Level1)
{
    sptr<NfcBasicProxyTestStub> stub = new NfcBasicProxyTestStub(SUCCESS_CODE, ReplyType::INT);
    NfcBasicProxy proxy(stub);
    MessageParcel data;
    MessageOption option;
    int result = 0;
    int ret = proxy.SendRequestExpectReplyInt(TEST_CMD, data, option, result);
    ASSERT_TRUE(ret == SUCCESS_CODE);
    ASSERT_TRUE(result == TEST_INT_VALUE);
}

/**
 * @tc.name: SendRequestExpectReplyInt002
 * @tc.desc: Test int reply without status code, hits ret != SUCCESS.
 * @tc.type: FUNC
 */
HWTEST_F(NfcBasicProxyTest, SendRequestExpectReplyInt002, TestSize.Level1)
{
    sptr<NfcBasicProxyTestStub> stub = new NfcBasicProxyTestStub(FAILED_CODE, ReplyType::INT);
    NfcBasicProxy proxy(stub);
    MessageParcel data;
    MessageOption option;
    int result = 0;
    int ret = proxy.SendRequestExpectReplyInt(TEST_CMD, data, option, result);
    ASSERT_TRUE(ret == FAILED_CODE);
    ASSERT_TRUE(result == 0);
}

/**
 * @tc.name: SendRequestExpectReplyBool001
 * @tc.desc: Test bool reply without status code, hits ret == SUCCESS.
 * @tc.type: FUNC
 */
HWTEST_F(NfcBasicProxyTest, SendRequestExpectReplyBool001, TestSize.Level1)
{
    sptr<NfcBasicProxyTestStub> stub = new NfcBasicProxyTestStub(SUCCESS_CODE, ReplyType::BOOL);
    NfcBasicProxy proxy(stub);
    MessageParcel data;
    MessageOption option;
    bool result = false;
    int ret = proxy.SendRequestExpectReplyBool(TEST_CMD, data, option, result);
    ASSERT_TRUE(ret == SUCCESS_CODE);
    ASSERT_TRUE(result);
}

/**
 * @tc.name: SendRequestExpectReplyBool002
 * @tc.desc: Test bool reply without status code, hits ret != SUCCESS.
 * @tc.type: FUNC
 */
HWTEST_F(NfcBasicProxyTest, SendRequestExpectReplyBool002, TestSize.Level1)
{
    sptr<NfcBasicProxyTestStub> stub = new NfcBasicProxyTestStub(FAILED_CODE, ReplyType::BOOL);
    NfcBasicProxy proxy(stub);
    MessageParcel data;
    MessageOption option;
    bool result = false;
    int ret = proxy.SendRequestExpectReplyBool(TEST_CMD, data, option, result);
    ASSERT_TRUE(ret == FAILED_CODE);
    ASSERT_FALSE(result);
}

/**
 * @tc.name: SendRequestExpectReplyNone001
 * @tc.desc: Test SendRequestExpectReplyNone with success code.
 * @tc.type: FUNC
 */
HWTEST_F(NfcBasicProxyTest, SendRequestExpectReplyNone001, TestSize.Level1)
{
    sptr<NfcBasicProxyTestStub> stub = new NfcBasicProxyTestStub(SUCCESS_CODE, ReplyType::INT);
    NfcBasicProxy proxy(stub);
    MessageParcel data;
    MessageOption option;
    int ret = proxy.SendRequestExpectReplyNone(TEST_CMD, data, option);
    ASSERT_TRUE(ret == SUCCESS_CODE);
}

/**
 * @tc.name: SendRequestExpectReplyNone002
 * @tc.desc: Test SendRequestExpectReplyNone with failed code.
 * @tc.type: FUNC
 */
HWTEST_F(NfcBasicProxyTest, SendRequestExpectReplyNone002, TestSize.Level1)
{
    sptr<NfcBasicProxyTestStub> stub = new NfcBasicProxyTestStub(FAILED_CODE, ReplyType::INT);
    NfcBasicProxy proxy(stub);
    MessageParcel data;
    MessageOption option;
    int ret = proxy.SendRequestExpectReplyNone(TEST_CMD, data, option);
    ASSERT_TRUE(ret == FAILED_CODE);
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
