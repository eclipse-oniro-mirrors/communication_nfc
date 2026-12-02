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
#include <vector>

#include "element_name.h"
#include "ipc_object_stub.h"
#include "iremote_object.h"
#include "message_option.h"
#include "message_parcel.h"
#include "want.h"

#include "ipc/controller/on_card_emulation_notify_cb_proxy.h"
#include "ipc/controller/query_app_info_callback_proxy.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;

namespace {
constexpr int32_t SUCCESS_CODE = 0;
constexpr int32_t FAILED_CODE = -1;
constexpr uint32_t TEST_EVENT_TYPE = 3;
constexpr int32_t TEST_TOO_MANY_LEN = 2001;
constexpr int32_t TEST_ONE_LEN = 1;
constexpr int32_t TEST_ZERO_LEN = 0;
const char *TEST_APDU_DATA = "A000000001";
const char *TEST_BUNDLE_NAME = "test.Bundle";
const char *TEST_ABILITY_NAME = "test.Ability";
const char *KEY_TAG = "tag";
const char *KEY_HCE = "hce";
const char *KEY_OTHER = "other";

enum class VendorMode {
    ON_CARD,
    QUERY_TAG,
    QUERY_HCE,
    QUERY_OTHER,
};

class VendorProxyStub : public IPCObjectStub {
public:
    explicit VendorProxyStub(VendorMode mode)
        : IPCObjectStub(u"nfc.ipc.vendor.proxy.test"), mode_(mode) {}

    int OnRemoteRequest(uint32_t code, MessageParcel &data, MessageParcel &reply, MessageOption &option) override
    {
        (void)code;
        (void)option;
        requestCount_++;
        (void)data.ReadInterfaceToken();
        (void)data.ReadInt32();
        if (mode_ == VendorMode::ON_CARD) {
            eventType_ = static_cast<uint32_t>(data.ReadInt32());
            apduData_ = data.ReadString();
        } else {
            queryType_ = data.ReadString();
            if (queryType_ == KEY_TAG) {
                (void)data.ReadInt32Vector(&techList_);
            }
        }
        if (retCode_ != SUCCESS_CODE) {
            return retCode_;
        }
        if (mode_ == VendorMode::ON_CARD) {
            reply.WriteBool(replyBool_);
            return SUCCESS_CODE;
        }
        reply.WriteInt32(listLen_);
        if (!writeItems_) {
            return SUCCESS_CODE;
        }
        if (mode_ == VendorMode::QUERY_TAG) {
            AppExecFwk::ElementName element;
            element.SetBundleName(TEST_BUNDLE_NAME);
            element.SetAbilityName(TEST_ABILITY_NAME);
            for (int32_t i = 0; i < listLen_; i++) {
                element.Marshalling(reply);
            }
        } else if (mode_ == VendorMode::QUERY_HCE) {
            for (int32_t i = 0; i < listLen_; i++) {
                AAFwk::Want want;
                want.Marshalling(reply);
            }
        }
        return SUCCESS_CODE;
    }

public:
    VendorMode mode_;
    int32_t retCode_ = SUCCESS_CODE;
    int32_t listLen_ = TEST_ZERO_LEN;
    bool writeItems_ = false;
    bool replyBool_ = false;
    int requestCount_ = 0;
    uint32_t eventType_ = 0;
    std::string apduData_ = "";
    std::string queryType_ = "";
    std::vector<int> techList_ {};
};
} // namespace

class IpcVendorProxyTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void IpcVendorProxyTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase IpcVendorProxyTest." << std::endl;
}

void IpcVendorProxyTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase IpcVendorProxyTest." << std::endl;
}

void IpcVendorProxyTest::SetUp()
{
    std::cout << " SetUp IpcVendorProxyTest." << std::endl;
}

void IpcVendorProxyTest::TearDown()
{
    std::cout << " TearDown IpcVendorProxyTest." << std::endl;
}

/**
 * @tc.name: OnCardEmulationNotifyNullRemote001
 * @tc.desc: Test OnCardEmulationNotifyCbProxy when remote is null, no request is sent.
 * @tc.type: FUNC
 */
HWTEST_F(IpcVendorProxyTest, OnCardEmulationNotifyNullRemote001, TestSize.Level1)
{
    sptr<VendorProxyStub> stub = new VendorProxyStub(VendorMode::ON_CARD);
    OnCardEmulationNotifyCbProxy proxy(nullptr);
    bool ret = proxy.OnCardEmulationNotify(TEST_EVENT_TYPE, TEST_APDU_DATA);
    ASSERT_FALSE(ret);
    ASSERT_TRUE(stub->requestCount_ == 0);
}

/**
 * @tc.name: OnCardEmulationNotifySendError001
 * @tc.desc: Test OnCardEmulationNotifyCbProxy when SendRequest fails, payload still marshalled.
 * @tc.type: FUNC
 */
HWTEST_F(IpcVendorProxyTest, OnCardEmulationNotifySendError001, TestSize.Level1)
{
    sptr<VendorProxyStub> stub = new VendorProxyStub(VendorMode::ON_CARD);
    stub->retCode_ = FAILED_CODE;
    OnCardEmulationNotifyCbProxy proxy(stub);
    bool ret = proxy.OnCardEmulationNotify(TEST_EVENT_TYPE, TEST_APDU_DATA);
    ASSERT_FALSE(ret);
    ASSERT_TRUE(stub->eventType_ == TEST_EVENT_TYPE);
    ASSERT_TRUE(stub->apduData_ == TEST_APDU_DATA);
}

/**
 * @tc.name: OnCardEmulationNotifyTrue001
 * @tc.desc: Test OnCardEmulationNotifyCbProxy with success reply true.
 * @tc.type: FUNC
 */
HWTEST_F(IpcVendorProxyTest, OnCardEmulationNotifyTrue001, TestSize.Level1)
{
    sptr<VendorProxyStub> stub = new VendorProxyStub(VendorMode::ON_CARD);
    stub->replyBool_ = true;
    OnCardEmulationNotifyCbProxy proxy(stub);
    bool ret = proxy.OnCardEmulationNotify(TEST_EVENT_TYPE, TEST_APDU_DATA);
    ASSERT_TRUE(ret);
}

/**
 * @tc.name: OnCardEmulationNotifyFalse001
 * @tc.desc: Test OnCardEmulationNotifyCbProxy with success reply false.
 * @tc.type: FUNC
 */
HWTEST_F(IpcVendorProxyTest, OnCardEmulationNotifyFalse001, TestSize.Level1)
{
    sptr<VendorProxyStub> stub = new VendorProxyStub(VendorMode::ON_CARD);
    stub->replyBool_ = false;
    OnCardEmulationNotifyCbProxy proxy(stub);
    bool ret = proxy.OnCardEmulationNotify(TEST_EVENT_TYPE, TEST_APDU_DATA);
    ASSERT_FALSE(ret);
}

/**
 * @tc.name: QueryAppInfoNullRemote001
 * @tc.desc: Test QueryAppInfoCallbackProxy when remote is null, no request is sent.
 * @tc.type: FUNC
 */
HWTEST_F(IpcVendorProxyTest, QueryAppInfoNullRemote001, TestSize.Level1)
{
    sptr<VendorProxyStub> stub = new VendorProxyStub(VendorMode::QUERY_TAG);
    QueryAppInfoCallbackProxy proxy(nullptr);
    std::vector<AAFwk::Want> hceAppList;
    std::vector<AppExecFwk::ElementName> elementNameList;
    bool ret = proxy.OnQueryAppInfo(KEY_TAG, {}, hceAppList, elementNameList);
    ASSERT_FALSE(ret);
    ASSERT_TRUE(stub->requestCount_ == 0);
}

/**
 * @tc.name: QueryAppInfoTagSendError001
 * @tc.desc: Test QueryAppInfoCallbackProxy tag path when SendRequest fails.
 * @tc.type: FUNC
 */
HWTEST_F(IpcVendorProxyTest, QueryAppInfoTagSendError001, TestSize.Level1)
{
    sptr<VendorProxyStub> stub = new VendorProxyStub(VendorMode::QUERY_TAG);
    stub->retCode_ = FAILED_CODE;
    QueryAppInfoCallbackProxy proxy(stub);
    std::vector<AAFwk::Want> hceAppList;
    std::vector<AppExecFwk::ElementName> elementNameList;
    bool ret = proxy.OnQueryAppInfo(KEY_TAG, {}, hceAppList, elementNameList);
    ASSERT_FALSE(ret);
    ASSERT_TRUE(stub->queryType_ == KEY_TAG);
}

/**
 * @tc.name: QueryAppInfoTagTooMany001
 * @tc.desc: Test QueryAppInfoCallbackProxy tag path when reply length exceeds the max.
 * @tc.type: FUNC
 */
HWTEST_F(IpcVendorProxyTest, QueryAppInfoTagTooMany001, TestSize.Level1)
{
    sptr<VendorProxyStub> stub = new VendorProxyStub(VendorMode::QUERY_TAG);
    stub->listLen_ = TEST_TOO_MANY_LEN;
    QueryAppInfoCallbackProxy proxy(stub);
    std::vector<AAFwk::Want> hceAppList;
    std::vector<AppExecFwk::ElementName> elementNameList;
    bool ret = proxy.OnQueryAppInfo(KEY_TAG, {}, hceAppList, elementNameList);
    ASSERT_FALSE(ret);
    ASSERT_TRUE(elementNameList.size() == 0);
}

/**
 * @tc.name: QueryAppInfoTagNegative001
 * @tc.desc: Test QueryAppInfoCallbackProxy tag path when reply length is negative.
 * @tc.type: FUNC
 */
HWTEST_F(IpcVendorProxyTest, QueryAppInfoTagNegative001, TestSize.Level1)
{
    sptr<VendorProxyStub> stub = new VendorProxyStub(VendorMode::QUERY_TAG);
    stub->listLen_ = -1;
    QueryAppInfoCallbackProxy proxy(stub);
    std::vector<AAFwk::Want> hceAppList;
    std::vector<AppExecFwk::ElementName> elementNameList;
    bool ret = proxy.OnQueryAppInfo(KEY_TAG, {}, hceAppList, elementNameList);
    ASSERT_FALSE(ret);
}

/**
 * @tc.name: QueryAppInfoTagZero001
 * @tc.desc: Test QueryAppInfoCallbackProxy tag path with zero apps.
 * @tc.type: FUNC
 */
HWTEST_F(IpcVendorProxyTest, QueryAppInfoTagZero001, TestSize.Level1)
{
    sptr<VendorProxyStub> stub = new VendorProxyStub(VendorMode::QUERY_TAG);
    stub->listLen_ = TEST_ZERO_LEN;
    QueryAppInfoCallbackProxy proxy(stub);
    std::vector<AAFwk::Want> hceAppList;
    std::vector<AppExecFwk::ElementName> elementNameList;
    bool ret = proxy.OnQueryAppInfo(KEY_TAG, {}, hceAppList, elementNameList);
    ASSERT_TRUE(ret);
    ASSERT_TRUE(elementNameList.size() == 0);
}

/**
 * @tc.name: QueryAppInfoTagSuccess001
 * @tc.desc: Test QueryAppInfoCallbackProxy tag path with one valid element.
 * @tc.type: FUNC
 */
HWTEST_F(IpcVendorProxyTest, QueryAppInfoTagSuccess001, TestSize.Level1)
{
    sptr<VendorProxyStub> stub = new VendorProxyStub(VendorMode::QUERY_TAG);
    stub->listLen_ = TEST_ONE_LEN;
    stub->writeItems_ = true;
    QueryAppInfoCallbackProxy proxy(stub);
    std::vector<AAFwk::Want> hceAppList;
    std::vector<AppExecFwk::ElementName> elementNameList;
    bool ret = proxy.OnQueryAppInfo(KEY_TAG, {}, hceAppList, elementNameList);
    ASSERT_TRUE(ret);
    ASSERT_TRUE(elementNameList.size() == 1);
    ASSERT_TRUE(elementNameList[0].GetBundleName() == TEST_BUNDLE_NAME);
}

/**
 * @tc.name: QueryAppInfoHceSendError001
 * @tc.desc: Test QueryAppInfoCallbackProxy hce path when SendRequest fails.
 * @tc.type: FUNC
 */
HWTEST_F(IpcVendorProxyTest, QueryAppInfoHceSendError001, TestSize.Level1)
{
    sptr<VendorProxyStub> stub = new VendorProxyStub(VendorMode::QUERY_HCE);
    stub->retCode_ = FAILED_CODE;
    QueryAppInfoCallbackProxy proxy(stub);
    std::vector<AAFwk::Want> hceAppList;
    std::vector<AppExecFwk::ElementName> elementNameList;
    bool ret = proxy.OnQueryAppInfo(KEY_HCE, {}, hceAppList, elementNameList);
    ASSERT_FALSE(ret);
    ASSERT_TRUE(stub->queryType_ == KEY_HCE);
}

/**
 * @tc.name: QueryAppInfoHceTooMany001
 * @tc.desc: Test QueryAppInfoCallbackProxy hce path when reply length exceeds the max.
 * @tc.type: FUNC
 */
HWTEST_F(IpcVendorProxyTest, QueryAppInfoHceTooMany001, TestSize.Level1)
{
    sptr<VendorProxyStub> stub = new VendorProxyStub(VendorMode::QUERY_HCE);
    stub->listLen_ = TEST_TOO_MANY_LEN;
    QueryAppInfoCallbackProxy proxy(stub);
    std::vector<AAFwk::Want> hceAppList;
    std::vector<AppExecFwk::ElementName> elementNameList;
    bool ret = proxy.OnQueryAppInfo(KEY_HCE, {}, hceAppList, elementNameList);
    ASSERT_FALSE(ret);
    ASSERT_TRUE(hceAppList.size() == 0);
}

/**
 * @tc.name: QueryAppInfoHceZero001
 * @tc.desc: Test QueryAppInfoCallbackProxy hce path with zero apps.
 * @tc.type: FUNC
 */
HWTEST_F(IpcVendorProxyTest, QueryAppInfoHceZero001, TestSize.Level1)
{
    sptr<VendorProxyStub> stub = new VendorProxyStub(VendorMode::QUERY_HCE);
    stub->listLen_ = TEST_ZERO_LEN;
    QueryAppInfoCallbackProxy proxy(stub);
    std::vector<AAFwk::Want> hceAppList;
    std::vector<AppExecFwk::ElementName> elementNameList;
    bool ret = proxy.OnQueryAppInfo(KEY_HCE, {}, hceAppList, elementNameList);
    ASSERT_TRUE(ret);
    ASSERT_TRUE(hceAppList.size() == 0);
}

/**
 * @tc.name: QueryAppInfoHceSuccess001
 * @tc.desc: Test QueryAppInfoCallbackProxy hce path with one valid element.
 * @tc.type: FUNC
 */
HWTEST_F(IpcVendorProxyTest, QueryAppInfoHceSuccess001, TestSize.Level1)
{
    sptr<VendorProxyStub> stub = new VendorProxyStub(VendorMode::QUERY_HCE);
    stub->listLen_ = TEST_ONE_LEN;
    stub->writeItems_ = true;
    QueryAppInfoCallbackProxy proxy(stub);
    std::vector<AAFwk::Want> hceAppList;
    std::vector<AppExecFwk::ElementName> elementNameList;
    bool ret = proxy.OnQueryAppInfo(KEY_HCE, {}, hceAppList, elementNameList);
    ASSERT_TRUE(ret);
    ASSERT_TRUE(hceAppList.size() == 1);
}

/**
 * @tc.name: QueryAppInfoUnknownType001
 * @tc.desc: Test QueryAppInfoCallbackProxy with unknown query type, hits fall through branch.
 * @tc.type: FUNC
 */
HWTEST_F(IpcVendorProxyTest, QueryAppInfoUnknownType001, TestSize.Level1)
{
    sptr<VendorProxyStub> stub = new VendorProxyStub(VendorMode::QUERY_OTHER);
    QueryAppInfoCallbackProxy proxy(stub);
    std::vector<AAFwk::Want> hceAppList;
    std::vector<AppExecFwk::ElementName> elementNameList;
    bool ret = proxy.OnQueryAppInfo(KEY_OTHER, {}, hceAppList, elementNameList);
    ASSERT_FALSE(ret);
    ASSERT_TRUE(stub->queryType_ == KEY_OTHER);
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
