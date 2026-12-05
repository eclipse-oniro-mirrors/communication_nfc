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

#include "inci_tag_interface.h"
#include "nfc_sdk_common.h"
#include "nci_tag_impl_default.h"
#include "tag_native_impl.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class TestNciTagListener : public NCI::INciTagInterface::ITagListener {
public:
    void OnTagDiscovered(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        discovered_ = true;
    }

    void OnTagLost(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        lost_ = true;
    }

    bool discovered_ = false;
    bool lost_ = false;
};

class NciTagImplDefaultTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();

    static std::shared_ptr<NCI::TagHost> CreateTagHost();
};

std::shared_ptr<NCI::TagHost> NciTagImplDefaultTest::CreateTagHost()
{
    std::vector<int> tagTechList;
    tagTechList.push_back(static_cast<int>(KITS::TagTechnology::NFC_A_TECH));
    std::vector<uint32_t> tagRfDiscIdList;
    tagRfDiscIdList.push_back(1);
    std::vector<uint32_t> tagActivatedProtocols;
    tagActivatedProtocols.push_back(0x04);
    std::string tagUid = "04A2B3C4";
    std::vector<std::string> tagPollBytes;
    tagPollBytes.push_back("00");
    std::vector<std::string> tagActivatedBytes;
    tagActivatedBytes.push_back("00");
    int connectedTechIndex = 0;
    return std::make_shared<NCI::TagHost>(tagTechList, tagRfDiscIdList, tagActivatedProtocols, tagUid,
        tagPollBytes, tagActivatedBytes, connectedTechIndex);
}

void NciTagImplDefaultTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NciTagImplDefaultTest." << std::endl;
}

void NciTagImplDefaultTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NciTagImplDefaultTest." << std::endl;
}

void NciTagImplDefaultTest::SetUp()
{
    std::cout << " SetUp NciTagImplDefaultTest." << std::endl;
}

void NciTagImplDefaultTest::TearDown()
{
    std::cout << " TearDown NciTagImplDefaultTest." << std::endl;
}

/**
 * @tc.name: GetTechList001
 * @tc.desc: Test NciTagImplDefault GetTechList with unknown tag disc id.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, GetTechList001, TestSize.Level1)
{
    NCI::NciTagImplDefault nciTagImplDefault;
    std::vector<int> techList = nciTagImplDefault.GetTechList(999);
    ASSERT_TRUE(techList.empty() == true);
}

/**
 * @tc.name: GetConnectedTech001
 * @tc.desc: Test NciTagImplDefault GetConnectedTech with unknown tag disc id.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, GetConnectedTech001, TestSize.Level1)
{
    NCI::NciTagImplDefault nciTagImplDefault;
    uint32_t connectedTech = nciTagImplDefault.GetConnectedTech(999);
    ASSERT_TRUE(connectedTech == 0);
}

/**
 * @tc.name: GetTechExtrasData001
 * @tc.desc: Test NciTagImplDefault GetTechExtrasData with unknown tag disc id.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, GetTechExtrasData001, TestSize.Level1)
{
    NCI::NciTagImplDefault nciTagImplDefault;
    std::vector<AppExecFwk::PacMap> techExtrasData = nciTagImplDefault.GetTechExtrasData(999);
    ASSERT_TRUE(techExtrasData.empty() == true);
}

/**
 * @tc.name: GetTagUid001
 * @tc.desc: Test NciTagImplDefault GetTagUid with unknown tag disc id.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, GetTagUid001, TestSize.Level1)
{
    NCI::NciTagImplDefault nciTagImplDefault;
    std::string tagUid = nciTagImplDefault.GetTagUid(999);
    ASSERT_TRUE(tagUid == "");
}

/**
 * @tc.name: SetTagListener001
 * @tc.desc: Test NciTagImplDefault SetTagListener propagate to TagNativeImpl.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, SetTagListener001, TestSize.Level1)
{
    std::shared_ptr<TestNciTagListener> tagListener = std::make_shared<TestNciTagListener>();
    NCI::NciTagImplDefault nciTagImplDefault;
    nciTagImplDefault.SetTagListener(tagListener);
    NCI::TagNativeImpl::GetInstance().OnTagLost(666);
    ASSERT_TRUE(tagListener->lost_ == true);
}

/**
 * @tc.name: GetTechList002
 * @tc.desc: Test NciTagImplDefault GetTechList with registered tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, GetTechList002, TestSize.Level1)
{
    std::shared_ptr<TestNciTagListener> tagListener = std::make_shared<TestNciTagListener>();
    NCI::TagNativeImpl::GetInstance().SetTagListener(tagListener);
    std::shared_ptr<NCI::TagHost> tagHost = CreateTagHost();
    NCI::TagNativeImpl::GetInstance().OnTagDiscovered(55, tagHost);
    NCI::NciTagImplDefault nciTagImplDefault;
    std::vector<int> techList = nciTagImplDefault.GetTechList(55);
    ASSERT_TRUE(techList.empty() == false);
    NCI::TagNativeImpl::GetInstance().OnTagLost(55);
    ASSERT_TRUE(tagListener->lost_ == true);
}

/**
 * @tc.name: GetTagUid002
 * @tc.desc: Test NciTagImplDefault GetTagUid with registered tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, GetTagUid002, TestSize.Level1)
{
    std::shared_ptr<TestNciTagListener> tagListener = std::make_shared<TestNciTagListener>();
    NCI::TagNativeImpl::GetInstance().SetTagListener(tagListener);
    std::shared_ptr<NCI::TagHost> tagHost = CreateTagHost();
    NCI::TagNativeImpl::GetInstance().OnTagDiscovered(54, tagHost);
    NCI::NciTagImplDefault nciTagImplDefault;
    std::string tagUid = nciTagImplDefault.GetTagUid(54);
    ASSERT_TRUE(tagUid == "04A2B3C4");
    NCI::TagNativeImpl::GetInstance().OnTagLost(54);
    ASSERT_TRUE(tagListener->lost_ == true);
}

/**
 * @tc.name: GetConnectedTech002
 * @tc.desc: Test NciTagImplDefault GetConnectedTech with registered tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, GetConnectedTech002, TestSize.Level1)
{
    std::shared_ptr<TestNciTagListener> tagListener = std::make_shared<TestNciTagListener>();
    NCI::TagNativeImpl::GetInstance().SetTagListener(tagListener);
    std::shared_ptr<NCI::TagHost> tagHost = CreateTagHost();
    NCI::TagNativeImpl::GetInstance().OnTagDiscovered(53, tagHost);
    NCI::NciTagImplDefault nciTagImplDefault;
    uint32_t connectedTech = nciTagImplDefault.GetConnectedTech(53);
    ASSERT_TRUE(connectedTech == static_cast<uint32_t>(tagHost->GetConnectedTech()));
    NCI::TagNativeImpl::GetInstance().OnTagLost(53);
}

/**
 * @tc.name: GetTechExtrasData002
 * @tc.desc: Test NciTagImplDefault GetTechExtrasData with registered tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, GetTechExtrasData002, TestSize.Level1)
{
    std::shared_ptr<TestNciTagListener> tagListener = std::make_shared<TestNciTagListener>();
    NCI::TagNativeImpl::GetInstance().SetTagListener(tagListener);
    std::shared_ptr<NCI::TagHost> tagHost = CreateTagHost();
    NCI::TagNativeImpl::GetInstance().OnTagDiscovered(52, tagHost);
    NCI::NciTagImplDefault nciTagImplDefault;
    std::vector<AppExecFwk::PacMap> techExtrasData = nciTagImplDefault.GetTechExtrasData(52);
    ASSERT_TRUE(techExtrasData.size() == tagHost->GetTechExtrasData().size());
    NCI::TagNativeImpl::GetInstance().OnTagLost(52);
}

/**
 * @tc.name: ConnectDisconnect001
 * @tc.desc: Test NciTagImplDefault Connect and Disconnect with registered tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, ConnectDisconnect001, TestSize.Level1)
{
    std::shared_ptr<TestNciTagListener> tagListener = std::make_shared<TestNciTagListener>();
    NCI::TagNativeImpl::GetInstance().SetTagListener(tagListener);
    std::shared_ptr<NCI::TagHost> tagHost = CreateTagHost();
    NCI::TagNativeImpl::GetInstance().OnTagDiscovered(51, tagHost);
    NCI::NciTagImplDefault nciTagImplDefault;
    bool connect = nciTagImplDefault.Connect(51, static_cast<uint32_t>(KITS::TagTechnology::NFC_A_TECH));
    ASSERT_TRUE(connect == false);
    bool disconnect = nciTagImplDefault.Disconnect(51);
    ASSERT_TRUE(disconnect == true);
    NCI::TagNativeImpl::GetInstance().OnTagLost(51);
}

/**
 * @tc.name: ReconnectTransceive001
 * @tc.desc: Test NciTagImplDefault Reconnect and Transceive with registered tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, ReconnectTransceive001, TestSize.Level1)
{
    std::shared_ptr<TestNciTagListener> tagListener = std::make_shared<TestNciTagListener>();
    NCI::TagNativeImpl::GetInstance().SetTagListener(tagListener);
    std::shared_ptr<NCI::TagHost> tagHost = CreateTagHost();
    NCI::TagNativeImpl::GetInstance().OnTagDiscovered(50, tagHost);
    NCI::NciTagImplDefault nciTagImplDefault;
    bool reconnect = nciTagImplDefault.Reconnect(50);
    ASSERT_TRUE(reconnect == true);
    std::string command = "9060000000";
    std::string response = "";
    nciTagImplDefault.Transceive(50, command, response);
    ASSERT_TRUE(response == "");
    NCI::TagNativeImpl::GetInstance().OnTagLost(50);
}

/**
 * @tc.name: NdefMethods001
 * @tc.desc: Test NciTagImplDefault ndef methods with registered non-ndef tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, NdefMethods001, TestSize.Level1)
{
    std::shared_ptr<TestNciTagListener> tagListener = std::make_shared<TestNciTagListener>();
    NCI::TagNativeImpl::GetInstance().SetTagListener(tagListener);
    std::shared_ptr<NCI::TagHost> tagHost = CreateTagHost();
    NCI::TagNativeImpl::GetInstance().OnTagDiscovered(49, tagHost);
    NCI::NciTagImplDefault nciTagImplDefault;
    ASSERT_TRUE(nciTagImplDefault.ReadNdef(49) == "");
    nciTagImplDefault.FindNdefTech(49);
    ASSERT_TRUE(nciTagImplDefault.FindNdefTech(49) == "");
    std::string command = "00A40400";
    ASSERT_TRUE(nciTagImplDefault.WriteNdef(49, command) == false);
    ASSERT_TRUE(nciTagImplDefault.FormatNdef(49, "") == false);
    ASSERT_TRUE(nciTagImplDefault.SetNdefReadOnly(49) == false);
    std::vector<int> ndefInfo;
    ASSERT_TRUE(nciTagImplDefault.DetectNdefInfo(49, ndefInfo) == false);
    NCI::TagNativeImpl::GetInstance().OnTagLost(49);
}

/**
 * @tc.name: FieldChecking001
 * @tc.desc: Test NciTagImplDefault field checking methods with registered tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, FieldChecking001, TestSize.Level1)
{
    std::shared_ptr<TestNciTagListener> tagListener = std::make_shared<TestNciTagListener>();
    NCI::TagNativeImpl::GetInstance().SetTagListener(tagListener);
    std::shared_ptr<NCI::TagHost> tagHost = CreateTagHost();
    NCI::TagNativeImpl::GetInstance().OnTagDiscovered(48, tagHost);
    NCI::NciTagImplDefault nciTagImplDefault;
    bool isTagFieldOn = nciTagImplDefault.IsTagFieldOn(48);
    ASSERT_TRUE(isTagFieldOn == false);
    nciTagImplDefault.StartFieldOnChecking(48, 100);
    nciTagImplDefault.StopFieldChecking();
    ASSERT_TRUE(NCI::TagNativeImpl::GetInstance().GetTag(48).lock() != nullptr);
    NCI::TagNativeImpl::GetInstance().OnTagLost(48);
}

/**
 * @tc.name: Timeout001
 * @tc.desc: Test NciTagImplDefault timeout methods with registered tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, Timeout001, TestSize.Level1)
{
    std::shared_ptr<TestNciTagListener> tagListener = std::make_shared<TestNciTagListener>();
    NCI::TagNativeImpl::GetInstance().SetTagListener(tagListener);
    std::shared_ptr<NCI::TagHost> tagHost = CreateTagHost();
    NCI::TagNativeImpl::GetInstance().OnTagDiscovered(47, tagHost);
    NCI::NciTagImplDefault nciTagImplDefault;
    uint32_t technology = static_cast<uint32_t>(KITS::TagTechnology::NFC_A_TECH);
    nciTagImplDefault.SetTimeout(47, 1000, technology);
    uint32_t timeout = 0;
    nciTagImplDefault.GetTimeout(47, timeout, technology);
    ASSERT_TRUE(timeout == tagHost->GetTimeout(technology));
    nciTagImplDefault.ResetTimeout(47);
    ASSERT_TRUE(NCI::TagNativeImpl::GetInstance().GetTag(47).lock() != nullptr);
    NCI::TagNativeImpl::GetInstance().OnTagLost(47);
}
}
}
}
