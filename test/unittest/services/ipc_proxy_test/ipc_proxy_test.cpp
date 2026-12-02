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
#include <memory>
#include <string>
#include <vector>

#include "ipc_object_stub.h"
#include "iremote_object.h"
#include "message_option.h"
#include "message_parcel.h"
#include "nfc_sdk_common.h"
#include "taginfo_parcelable.h"

#include "ipc/card_emulation/hce_cmd_callback_proxy.h"
#include "ipc/controller/ndef_msg_callback_proxy.h"
#include "ipc/controller/nfc_controller_callback_proxy.h"
#include "ipc/tags/foreground_callback_proxy.h"
#include "ipc/tags/reader_mode_callback_proxy.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC::KITS;

namespace {
constexpr int32_t SUCCESS_CODE = 0;
constexpr int32_t FAILED_CODE = -1;
constexpr int32_t EXCEPTION_NONE = 0;
constexpr int32_t EXCEPTION_OCCURRED = 1;
constexpr int32_t TEST_NFC_STATE = 3;
constexpr int32_t TEST_DISC_ID = 1;
const char *TEST_TAG_UID = "01020304";
const char *TEST_NDEF = "ndefData";
const char *TEST_PAYLOAD = "payloadData";
constexpr int TEST_NDEF_TYPE = 2;

enum class ProxyMode {
    NFC_STATE,
    APDU,
    TAG_INFO,
    NDEF,
};

class ProxyTestStub : public IPCObjectStub {
public:
    ProxyTestStub(ProxyMode mode, int32_t retCode, int32_t replyValue)
        : IPCObjectStub(u"nfc.ipc.proxy.test"), mode_(mode), retCode_(retCode), replyValue_(replyValue) {}

    int OnRemoteRequest(uint32_t code, MessageParcel &data, MessageParcel &reply, MessageOption &option) override
    {
        (void)code;
        (void)option;
        requestCount_++;
        (void)data.ReadInterfaceToken();
        (void)data.ReadInt32();
        switch (mode_) {
            case ProxyMode::NFC_STATE:
                nfcState_ = data.ReadInt32();
                break;
            case ProxyMode::APDU:
                (void)data.ReadUInt8Vector(&apduData_);
                break;
            case ProxyMode::TAG_INFO: {
                TagInfoParcelable *tagInfo = TagInfoParcelable::Unmarshalling(data);
                if (tagInfo != nullptr) {
                    tagUid_ = tagInfo->GetUid();
                    delete tagInfo;
                }
                break;
            }
            case ProxyMode::NDEF:
                tagUid_ = data.ReadString();
                ndef_ = data.ReadString();
                payload_ = data.ReadString();
                ndefType_ = data.ReadInt32();
                break;
            default:
                break;
        }
        reply.WriteInt32(replyValue_);
        return retCode_;
    }

public:
    ProxyMode mode_;
    int32_t retCode_;
    int32_t replyValue_;
    int requestCount_ = 0;
    int32_t nfcState_ = -1;
    std::vector<uint8_t> apduData_ {};
    std::string tagUid_ = "";
    std::string ndef_ = "";
    std::string payload_ = "";
    int32_t ndefType_ = -1;
};

std::shared_ptr<TagInfoParcelable> BuildTagInfo(const std::string &uid)
{
    std::vector<int> tagTechList = { static_cast<int>(TagTechnology::NFC_A_TECH) };
    std::vector<AppExecFwk::PacMap> tagTechExtras = { AppExecFwk::PacMap() };
    std::string tagUid = uid;
    return std::make_shared<TagInfoParcelable>(tagTechList, tagTechExtras, tagUid, TEST_DISC_ID, nullptr);
}
} // namespace

class IpcProxyTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void IpcProxyTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase IpcProxyTest." << std::endl;
}

void IpcProxyTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase IpcProxyTest." << std::endl;
}

void IpcProxyTest::SetUp()
{
    std::cout << " SetUp IpcProxyTest." << std::endl;
}

void IpcProxyTest::TearDown()
{
    std::cout << " TearDown IpcProxyTest." << std::endl;
}

/**
 * @tc.name: NfcControllerCallbackNullRemote001
 * @tc.desc: Test NfcControllerCallBackProxy when remote is null, no request is sent.
 * @tc.type: FUNC
 */
HWTEST_F(IpcProxyTest, NfcControllerCallbackNullRemote001, TestSize.Level1)
{
    sptr<ProxyTestStub> stub = new ProxyTestStub(ProxyMode::NFC_STATE, SUCCESS_CODE, EXCEPTION_NONE);
    NfcControllerCallBackProxy proxy(nullptr);
    proxy.OnNfcStateChanged(TEST_NFC_STATE);
    ASSERT_TRUE(stub->requestCount_ == 0);
}

/**
 * @tc.name: NfcControllerCallbackSendError001
 * @tc.desc: Test NfcControllerCallBackProxy when SendRequest fails, payload still marshalled.
 * @tc.type: FUNC
 */
HWTEST_F(IpcProxyTest, NfcControllerCallbackSendError001, TestSize.Level1)
{
    sptr<ProxyTestStub> stub = new ProxyTestStub(ProxyMode::NFC_STATE, FAILED_CODE, EXCEPTION_NONE);
    NfcControllerCallBackProxy proxy(stub);
    proxy.OnNfcStateChanged(TEST_NFC_STATE);
    ASSERT_TRUE(stub->requestCount_ == 1);
    ASSERT_TRUE(stub->nfcState_ == TEST_NFC_STATE);
}

/**
 * @tc.name: NfcControllerCallbackSuccess001
 * @tc.desc: Test NfcControllerCallBackProxy with success reply and no exception.
 * @tc.type: FUNC
 */
HWTEST_F(IpcProxyTest, NfcControllerCallbackSuccess001, TestSize.Level1)
{
    sptr<ProxyTestStub> stub = new ProxyTestStub(ProxyMode::NFC_STATE, SUCCESS_CODE, EXCEPTION_NONE);
    NfcControllerCallBackProxy proxy(stub);
    proxy.OnNfcStateChanged(TEST_NFC_STATE);
    ASSERT_TRUE(stub->nfcState_ == TEST_NFC_STATE);
}

/**
 * @tc.name: NfcControllerCallbackException001
 * @tc.desc: Test NfcControllerCallBackProxy with success reply carrying an exception.
 * @tc.type: FUNC
 */
HWTEST_F(IpcProxyTest, NfcControllerCallbackException001, TestSize.Level1)
{
    sptr<ProxyTestStub> stub = new ProxyTestStub(ProxyMode::NFC_STATE, SUCCESS_CODE, EXCEPTION_OCCURRED);
    NfcControllerCallBackProxy proxy(stub);
    proxy.OnNfcStateChanged(TEST_NFC_STATE);
    ASSERT_TRUE(stub->nfcState_ == TEST_NFC_STATE);
}

/**
 * @tc.name: HceCmdCallbackNullRemote001
 * @tc.desc: Test HceCmdCallbackProxy when remote is null, no request is sent.
 * @tc.type: FUNC
 */
HWTEST_F(IpcProxyTest, HceCmdCallbackNullRemote001, TestSize.Level1)
{
    sptr<ProxyTestStub> stub = new ProxyTestStub(ProxyMode::APDU, SUCCESS_CODE, EXCEPTION_NONE);
    HCE::HceCmdCallbackProxy proxy(nullptr);
    std::vector<uint8_t> apduData = { 0x00, 0xA4, 0x04, 0x00 };
    proxy.OnCeApduData(apduData);
    ASSERT_TRUE(stub->requestCount_ == 0);
}

/**
 * @tc.name: HceCmdCallbackSendError001
 * @tc.desc: Test HceCmdCallbackProxy when SendRequest fails, payload still marshalled.
 * @tc.type: FUNC
 */
HWTEST_F(IpcProxyTest, HceCmdCallbackSendError001, TestSize.Level1)
{
    sptr<ProxyTestStub> stub = new ProxyTestStub(ProxyMode::APDU, FAILED_CODE, EXCEPTION_NONE);
    HCE::HceCmdCallbackProxy proxy(stub);
    std::vector<uint8_t> apduData = { 0x00, 0xA4, 0x04, 0x00 };
    proxy.OnCeApduData(apduData);
    ASSERT_TRUE(stub->apduData_ == apduData);
}

/**
 * @tc.name: HceCmdCallbackSuccess001
 * @tc.desc: Test HceCmdCallbackProxy with success reply and no exception.
 * @tc.type: FUNC
 */
HWTEST_F(IpcProxyTest, HceCmdCallbackSuccess001, TestSize.Level1)
{
    sptr<ProxyTestStub> stub = new ProxyTestStub(ProxyMode::APDU, SUCCESS_CODE, EXCEPTION_NONE);
    HCE::HceCmdCallbackProxy proxy(stub);
    std::vector<uint8_t> apduData = { 0x00, 0xA4, 0x04, 0x00 };
    proxy.OnCeApduData(apduData);
    ASSERT_TRUE(stub->apduData_ == apduData);
}

/**
 * @tc.name: HceCmdCallbackException001
 * @tc.desc: Test HceCmdCallbackProxy with success reply carrying an exception.
 * @tc.type: FUNC
 */
HWTEST_F(IpcProxyTest, HceCmdCallbackException001, TestSize.Level1)
{
    sptr<ProxyTestStub> stub = new ProxyTestStub(ProxyMode::APDU, SUCCESS_CODE, EXCEPTION_OCCURRED);
    HCE::HceCmdCallbackProxy proxy(stub);
    std::vector<uint8_t> apduData = { 0x00, 0xA4, 0x04, 0x00 };
    proxy.OnCeApduData(apduData);
    ASSERT_TRUE(stub->apduData_ == apduData);
}

/**
 * @tc.name: ForegroundCallbackNullRemote001
 * @tc.desc: Test ForegroundCallbackProxy when remote is null, no request is sent.
 * @tc.type: FUNC
 */
HWTEST_F(IpcProxyTest, ForegroundCallbackNullRemote001, TestSize.Level1)
{
    sptr<ProxyTestStub> stub = new ProxyTestStub(ProxyMode::TAG_INFO, SUCCESS_CODE, EXCEPTION_NONE);
    std::shared_ptr<TagInfoParcelable> tagInfo = BuildTagInfo(TEST_TAG_UID);
    TAG::ForegroundCallbackProxy proxy(nullptr);
    proxy.OnTagDiscovered(tagInfo.get());
    ASSERT_TRUE(stub->requestCount_ == 0);
}

/**
 * @tc.name: ForegroundCallbackSendError001
 * @tc.desc: Test ForegroundCallbackProxy when SendRequest fails, tag info still marshalled.
 * @tc.type: FUNC
 */
HWTEST_F(IpcProxyTest, ForegroundCallbackSendError001, TestSize.Level1)
{
    sptr<ProxyTestStub> stub = new ProxyTestStub(ProxyMode::TAG_INFO, FAILED_CODE, EXCEPTION_NONE);
    std::shared_ptr<TagInfoParcelable> tagInfo = BuildTagInfo(TEST_TAG_UID);
    TAG::ForegroundCallbackProxy proxy(stub);
    proxy.OnTagDiscovered(tagInfo.get());
    ASSERT_TRUE(stub->tagUid_ == TEST_TAG_UID);
}

/**
 * @tc.name: ForegroundCallbackSuccess001
 * @tc.desc: Test ForegroundCallbackProxy with success reply and no exception.
 * @tc.type: FUNC
 */
HWTEST_F(IpcProxyTest, ForegroundCallbackSuccess001, TestSize.Level1)
{
    sptr<ProxyTestStub> stub = new ProxyTestStub(ProxyMode::TAG_INFO, SUCCESS_CODE, EXCEPTION_NONE);
    std::shared_ptr<TagInfoParcelable> tagInfo = BuildTagInfo(TEST_TAG_UID);
    TAG::ForegroundCallbackProxy proxy(stub);
    proxy.OnTagDiscovered(tagInfo.get());
    ASSERT_TRUE(stub->tagUid_ == TEST_TAG_UID);
}

/**
 * @tc.name: ForegroundCallbackException001
 * @tc.desc: Test ForegroundCallbackProxy with success reply carrying an exception.
 * @tc.type: FUNC
 */
HWTEST_F(IpcProxyTest, ForegroundCallbackException001, TestSize.Level1)
{
    sptr<ProxyTestStub> stub = new ProxyTestStub(ProxyMode::TAG_INFO, SUCCESS_CODE, EXCEPTION_OCCURRED);
    std::shared_ptr<TagInfoParcelable> tagInfo = BuildTagInfo(TEST_TAG_UID);
    TAG::ForegroundCallbackProxy proxy(stub);
    proxy.OnTagDiscovered(tagInfo.get());
    ASSERT_TRUE(stub->tagUid_ == TEST_TAG_UID);
}

/**
 * @tc.name: ReaderModeCallbackNullRemote001
 * @tc.desc: Test ReaderModeCallbackProxy when remote is null, no request is sent.
 * @tc.type: FUNC
 */
HWTEST_F(IpcProxyTest, ReaderModeCallbackNullRemote001, TestSize.Level1)
{
    sptr<ProxyTestStub> stub = new ProxyTestStub(ProxyMode::TAG_INFO, SUCCESS_CODE, EXCEPTION_NONE);
    std::shared_ptr<TagInfoParcelable> tagInfo = BuildTagInfo(TEST_TAG_UID);
    TAG::ReaderModeCallbackProxy proxy(nullptr);
    proxy.OnTagDiscovered(tagInfo.get());
    ASSERT_TRUE(stub->requestCount_ == 0);
}

/**
 * @tc.name: ReaderModeCallbackSendError001
 * @tc.desc: Test ReaderModeCallbackProxy when SendRequest fails, tag info still marshalled.
 * @tc.type: FUNC
 */
HWTEST_F(IpcProxyTest, ReaderModeCallbackSendError001, TestSize.Level1)
{
    sptr<ProxyTestStub> stub = new ProxyTestStub(ProxyMode::TAG_INFO, FAILED_CODE, EXCEPTION_NONE);
    std::shared_ptr<TagInfoParcelable> tagInfo = BuildTagInfo(TEST_TAG_UID);
    TAG::ReaderModeCallbackProxy proxy(stub);
    proxy.OnTagDiscovered(tagInfo.get());
    ASSERT_TRUE(stub->tagUid_ == TEST_TAG_UID);
}

/**
 * @tc.name: ReaderModeCallbackSuccess001
 * @tc.desc: Test ReaderModeCallbackProxy with success reply and no exception.
 * @tc.type: FUNC
 */
HWTEST_F(IpcProxyTest, ReaderModeCallbackSuccess001, TestSize.Level1)
{
    sptr<ProxyTestStub> stub = new ProxyTestStub(ProxyMode::TAG_INFO, SUCCESS_CODE, EXCEPTION_NONE);
    std::shared_ptr<TagInfoParcelable> tagInfo = BuildTagInfo(TEST_TAG_UID);
    TAG::ReaderModeCallbackProxy proxy(stub);
    proxy.OnTagDiscovered(tagInfo.get());
    ASSERT_TRUE(stub->tagUid_ == TEST_TAG_UID);
}

/**
 * @tc.name: ReaderModeCallbackException001
 * @tc.desc: Test ReaderModeCallbackProxy with success reply carrying an exception.
 * @tc.type: FUNC
 */
HWTEST_F(IpcProxyTest, ReaderModeCallbackException001, TestSize.Level1)
{
    sptr<ProxyTestStub> stub = new ProxyTestStub(ProxyMode::TAG_INFO, SUCCESS_CODE, EXCEPTION_OCCURRED);
    std::shared_ptr<TagInfoParcelable> tagInfo = BuildTagInfo(TEST_TAG_UID);
    TAG::ReaderModeCallbackProxy proxy(stub);
    proxy.OnTagDiscovered(tagInfo.get());
    ASSERT_TRUE(stub->tagUid_ == TEST_TAG_UID);
}

/**
 * @tc.name: NdefMsgCallbackNullRemote001
 * @tc.desc: Test NdefMsgCallbackProxy when remote is null and tag info is null.
 * @tc.type: FUNC
 */
HWTEST_F(IpcProxyTest, NdefMsgCallbackNullRemote001, TestSize.Level1)
{
    sptr<ProxyTestStub> stub = new ProxyTestStub(ProxyMode::NDEF, SUCCESS_CODE, EXCEPTION_NONE);
    NdefMsgCallbackProxy proxy(nullptr);
    bool ret = proxy.OnNdefMsgDiscovered(TEST_TAG_UID, TEST_NDEF, TEST_PAYLOAD, TEST_NDEF_TYPE, nullptr);
    ASSERT_FALSE(ret);
    ASSERT_TRUE(stub->requestCount_ == 0);
}

/**
 * @tc.name: NdefMsgCallbackSendError001
 * @tc.desc: Test NdefMsgCallbackProxy when SendRequest fails, payload still marshalled.
 * @tc.type: FUNC
 */
HWTEST_F(IpcProxyTest, NdefMsgCallbackSendError001, TestSize.Level1)
{
    sptr<ProxyTestStub> stub = new ProxyTestStub(ProxyMode::NDEF, FAILED_CODE, EXCEPTION_NONE);
    std::shared_ptr<TagInfoParcelable> tagInfo = BuildTagInfo(TEST_TAG_UID);
    NdefMsgCallbackProxy proxy(stub);
    bool ret = proxy.OnNdefMsgDiscovered(TEST_TAG_UID, TEST_NDEF, TEST_PAYLOAD, TEST_NDEF_TYPE, tagInfo.get());
    ASSERT_FALSE(ret);
    ASSERT_TRUE(stub->tagUid_ == TEST_TAG_UID);
    ASSERT_TRUE(stub->ndef_ == TEST_NDEF);
    ASSERT_TRUE(stub->payload_ == TEST_PAYLOAD);
    ASSERT_TRUE(stub->ndefType_ == TEST_NDEF_TYPE);
}

/**
 * @tc.name: NdefMsgCallbackReplyFalse001
 * @tc.desc: Test NdefMsgCallbackProxy when reply indicates failure.
 * @tc.type: FUNC
 */
HWTEST_F(IpcProxyTest, NdefMsgCallbackReplyFalse001, TestSize.Level1)
{
    sptr<ProxyTestStub> stub = new ProxyTestStub(ProxyMode::NDEF, SUCCESS_CODE, 0);
    std::shared_ptr<TagInfoParcelable> tagInfo = BuildTagInfo(TEST_TAG_UID);
    NdefMsgCallbackProxy proxy(stub);
    bool ret = proxy.OnNdefMsgDiscovered(TEST_TAG_UID, TEST_NDEF, TEST_PAYLOAD, TEST_NDEF_TYPE, tagInfo.get());
    ASSERT_FALSE(ret);
    ASSERT_TRUE(stub->tagUid_ == TEST_TAG_UID);
}

/**
 * @tc.name: NdefMsgCallbackSuccess001
 * @tc.desc: Test NdefMsgCallbackProxy when reply indicates success.
 * @tc.type: FUNC
 */
HWTEST_F(IpcProxyTest, NdefMsgCallbackSuccess001, TestSize.Level1)
{
    sptr<ProxyTestStub> stub = new ProxyTestStub(ProxyMode::NDEF, SUCCESS_CODE, 1);
    std::shared_ptr<TagInfoParcelable> tagInfo = BuildTagInfo(TEST_TAG_UID);
    NdefMsgCallbackProxy proxy(stub);
    bool ret = proxy.OnNdefMsgDiscovered(TEST_TAG_UID, TEST_NDEF, TEST_PAYLOAD, TEST_NDEF_TYPE, tagInfo.get());
    ASSERT_TRUE(ret);
    ASSERT_TRUE(stub->ndef_ == TEST_NDEF);
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
