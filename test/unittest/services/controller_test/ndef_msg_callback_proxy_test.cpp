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
#include "nfc_sdk_common.h"
#include "ndef_msg_callback_proxy.h"
#include "taginfo_parcelable.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class NdefMsgCallbackProxyTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();

    static std::shared_ptr<KITS::TagInfoParcelable> CreateTagInfo();
};

std::shared_ptr<KITS::TagInfoParcelable> NdefMsgCallbackProxyTest::CreateTagInfo()
{
    std::vector<int> tagTechList;
    tagTechList.push_back(static_cast<int>(KITS::TagTechnology::NFC_A_TECH));
    std::vector<AppExecFwk::PacMap> tagTechExtras;
    AppExecFwk::PacMap tagTechExtrasData;
    tagTechExtras.push_back(tagTechExtrasData);
    std::string tagUid = "04A2B3C4";
    int tagRfDiscId = 1;
    return std::make_shared<KITS::TagInfoParcelable>(tagTechList, tagTechExtras, tagUid, tagRfDiscId, nullptr);
}

void NdefMsgCallbackProxyTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NdefMsgCallbackProxyTest." << std::endl;
}

void NdefMsgCallbackProxyTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NdefMsgCallbackProxyTest." << std::endl;
}

void NdefMsgCallbackProxyTest::SetUp()
{
    std::cout << " SetUp NdefMsgCallbackProxyTest." << std::endl;
}

void NdefMsgCallbackProxyTest::TearDown()
{
    std::cout << " TearDown NdefMsgCallbackProxyTest." << std::endl;
}

/**
 * @tc.name: OnNdefMsgDiscovered001
 * @tc.desc: Test NdefMsgCallbackProxy OnNdefMsgDiscovered send request error.
 * @tc.type: FUNC
 */
HWTEST_F(NdefMsgCallbackProxyTest, OnNdefMsgDiscovered001, TestSize.Level1)
{
    sptr<IRemoteObject> remote = sptr<INdefMsgCallback>(new (std::nothrow) IRemoteStub<INdefMsgCallback>());
    NdefMsgCallbackProxy ndefMsgCallbackProxy(remote);
    std::string tagUid = "04A2B3C4";
    std::string ndef = "testNdef";
    std::string payload = "testPayload";
    int ndefMsgType = 0;
    KITS::TagInfoParcelable *tagInfo = nullptr;
    bool ret = ndefMsgCallbackProxy.OnNdefMsgDiscovered(tagUid, ndef, payload, ndefMsgType, tagInfo);
    ASSERT_TRUE(ret == false);
}

/**
 * @tc.name: OnNdefMsgDiscovered002
 * @tc.desc: Test NdefMsgCallbackProxy OnNdefMsgDiscovered with remote nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(NdefMsgCallbackProxyTest, OnNdefMsgDiscovered002, TestSize.Level1)
{
    sptr<IRemoteObject> remote = nullptr;
    NdefMsgCallbackProxy ndefMsgCallbackProxy(remote);
    std::string tagUid = "04A2B3C4";
    std::string ndef = "testNdef";
    std::string payload = "testPayload";
    int ndefMsgType = 0;
    KITS::TagInfoParcelable *tagInfo = nullptr;
    bool ret = ndefMsgCallbackProxy.OnNdefMsgDiscovered(tagUid, ndef, payload, ndefMsgType, tagInfo);
    ASSERT_TRUE(ret == false);
}

/**
 * @tc.name: OnNdefMsgDiscovered003
 * @tc.desc: Test NdefMsgCallbackProxy OnNdefMsgDiscovered marshalling tag info.
 * @tc.type: FUNC
 */
HWTEST_F(NdefMsgCallbackProxyTest, OnNdefMsgDiscovered003, TestSize.Level1)
{
    sptr<IRemoteObject> remote = sptr<INdefMsgCallback>(new (std::nothrow) IRemoteStub<INdefMsgCallback>());
    NdefMsgCallbackProxy ndefMsgCallbackProxy(remote);
    std::string tagUid = "04A2B3C4";
    std::string ndef = "testNdef";
    std::string payload = "testPayload";
    int ndefMsgType = 0;
    std::shared_ptr<KITS::TagInfoParcelable> tagInfo = CreateTagInfo();
    bool ret = ndefMsgCallbackProxy.OnNdefMsgDiscovered(tagUid, ndef, payload, ndefMsgType, tagInfo.get());
    ASSERT_TRUE(ret == false);
    ASSERT_TRUE(tagInfo != nullptr);
}
}
}
}
