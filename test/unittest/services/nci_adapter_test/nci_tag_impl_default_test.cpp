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
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "inci_tag_interface.h"
#include "nci_tag_impl_default.h"
#include "nfc_sdk_common.h"
#include "tag_host.h"
#include "tag_native_impl.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC::NCI;

namespace {
constexpr uint32_t KNOWN_TAG_ID = 0x1001;
constexpr uint32_t UNKNOWN_TAG_ID = 0x9999;
const char *TEST_TAG_UID = "5B7FCFA9";

class TagListenerMock : public INciTagInterface::ITagListener {
public:
    void OnTagDiscovered(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        discovered_++;
    }

    void OnTagLost(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        lost_++;
    }

public:
    int discovered_ = 0;
    int lost_ = 0;
};

std::shared_ptr<TagHost> BuildTestTagHost()
{
    std::vector<int> techList {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    std::vector<uint32_t> discIdList {0, 1, 2};
    std::vector<uint32_t> protocols {0x04};
    std::string uid = TEST_TAG_UID;
    std::vector<std::string> pollBytes {"00", "01", "02"};
    std::vector<std::string> actBytes = pollBytes;
    return std::make_shared<TagHost>(techList, discIdList, protocols, uid, pollBytes, actBytes, 0);
}

void EnsureKnownTagRegistered()
{
    static std::shared_ptr<TagListenerMock> listener = std::make_shared<TagListenerMock>();
    static std::shared_ptr<TagHost> host = BuildTestTagHost();
    TagNativeImpl::GetInstance().SetTagListener(listener);
    TagNativeImpl::GetInstance().OnTagDiscovered(KNOWN_TAG_ID, host);
}
} // namespace

class NciTagImplDefaultTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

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
 * @tc.desc: Test NciTagImplDefault GetTechList for known and unknown tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, GetTechList001, TestSize.Level1)
{
    EnsureKnownTagRegistered();
    NciTagImplDefault impl;
    ASSERT_FALSE(impl.GetTechList(KNOWN_TAG_ID).empty());
    ASSERT_TRUE(impl.GetTechList(UNKNOWN_TAG_ID).empty());
}

/**
 * @tc.name: GetConnectedTech001
 * @tc.desc: Test NciTagImplDefault GetConnectedTech for known and unknown tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, GetConnectedTech001, TestSize.Level1)
{
    EnsureKnownTagRegistered();
    NciTagImplDefault impl;
    impl.GetConnectedTech(KNOWN_TAG_ID);
    ASSERT_TRUE(impl.GetConnectedTech(UNKNOWN_TAG_ID) == 0);
}

/**
 * @tc.name: GetTechExtrasData001
 * @tc.desc: Test NciTagImplDefault GetTechExtrasData for known and unknown tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, GetTechExtrasData001, TestSize.Level1)
{
    EnsureKnownTagRegistered();
    NciTagImplDefault impl;
    impl.GetTechExtrasData(KNOWN_TAG_ID);
    ASSERT_TRUE(impl.GetTechExtrasData(UNKNOWN_TAG_ID).empty());
}

/**
 * @tc.name: GetTagUid001
 * @tc.desc: Test NciTagImplDefault GetTagUid for known and unknown tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, GetTagUid001, TestSize.Level1)
{
    EnsureKnownTagRegistered();
    NciTagImplDefault impl;
    ASSERT_TRUE(impl.GetTagUid(KNOWN_TAG_ID) == TEST_TAG_UID);
    ASSERT_TRUE(impl.GetTagUid(UNKNOWN_TAG_ID) == "");
}

/**
 * @tc.name: Connect001
 * @tc.desc: Test NciTagImplDefault Connect for known and unknown tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, Connect001, TestSize.Level1)
{
    EnsureKnownTagRegistered();
    NciTagImplDefault impl;
    impl.Connect(KNOWN_TAG_ID, static_cast<uint32_t>(KITS::TagTechnology::NFC_A_TECH));
    ASSERT_FALSE(impl.Connect(UNKNOWN_TAG_ID, static_cast<uint32_t>(KITS::TagTechnology::NFC_A_TECH)));
}

/**
 * @tc.name: Disconnect001
 * @tc.desc: Test NciTagImplDefault Disconnect for known and unknown tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, Disconnect001, TestSize.Level1)
{
    EnsureKnownTagRegistered();
    NciTagImplDefault impl;
    impl.Disconnect(KNOWN_TAG_ID);
    ASSERT_FALSE(impl.Disconnect(UNKNOWN_TAG_ID));
}

/**
 * @tc.name: Reconnect001
 * @tc.desc: Test NciTagImplDefault Reconnect for known and unknown tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, Reconnect001, TestSize.Level1)
{
    EnsureKnownTagRegistered();
    NciTagImplDefault impl;
    impl.Reconnect(KNOWN_TAG_ID);
    ASSERT_FALSE(impl.Reconnect(UNKNOWN_TAG_ID));
}

/**
 * @tc.name: Transceive001
 * @tc.desc: Test NciTagImplDefault Transceive for known and unknown tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, Transceive001, TestSize.Level1)
{
    EnsureKnownTagRegistered();
    NciTagImplDefault impl;
    std::string command = "00a40400";
    std::string response;
    impl.Transceive(KNOWN_TAG_ID, command, response);
    ASSERT_TRUE(impl.Transceive(UNKNOWN_TAG_ID, command, response) == 0);
}

/**
 * @tc.name: ReadNdef001
 * @tc.desc: Test NciTagImplDefault ReadNdef for known and unknown tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, ReadNdef001, TestSize.Level1)
{
    EnsureKnownTagRegistered();
    NciTagImplDefault impl;
    impl.ReadNdef(KNOWN_TAG_ID);
    ASSERT_TRUE(impl.ReadNdef(UNKNOWN_TAG_ID) == "");
}

/**
 * @tc.name: FindNdefTech001
 * @tc.desc: Test NciTagImplDefault FindNdefTech for known and unknown tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, FindNdefTech001, TestSize.Level1)
{
    EnsureKnownTagRegistered();
    NciTagImplDefault impl;
    impl.FindNdefTech(KNOWN_TAG_ID);
    ASSERT_TRUE(impl.FindNdefTech(UNKNOWN_TAG_ID) == "");
}

/**
 * @tc.name: WriteNdef001
 * @tc.desc: Test NciTagImplDefault WriteNdef for known and unknown tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, WriteNdef001, TestSize.Level1)
{
    EnsureKnownTagRegistered();
    NciTagImplDefault impl;
    std::string command = "00a40400";
    impl.WriteNdef(KNOWN_TAG_ID, command);
    ASSERT_FALSE(impl.WriteNdef(UNKNOWN_TAG_ID, command));
}

/**
 * @tc.name: FormatNdef001
 * @tc.desc: Test NciTagImplDefault FormatNdef for known and unknown tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, FormatNdef001, TestSize.Level1)
{
    EnsureKnownTagRegistered();
    NciTagImplDefault impl;
    impl.FormatNdef(KNOWN_TAG_ID, "01");
    ASSERT_FALSE(impl.FormatNdef(UNKNOWN_TAG_ID, "01"));
}

/**
 * @tc.name: SetNdefReadOnly001
 * @tc.desc: Test NciTagImplDefault SetNdefReadOnly for known and unknown tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, SetNdefReadOnly001, TestSize.Level1)
{
    EnsureKnownTagRegistered();
    NciTagImplDefault impl;
    impl.SetNdefReadOnly(KNOWN_TAG_ID);
    ASSERT_FALSE(impl.SetNdefReadOnly(UNKNOWN_TAG_ID));
}

/**
 * @tc.name: DetectNdefInfo001
 * @tc.desc: Test NciTagImplDefault DetectNdefInfo for known and unknown tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, DetectNdefInfo001, TestSize.Level1)
{
    EnsureKnownTagRegistered();
    NciTagImplDefault impl;
    std::vector<int> ndefInfo;
    impl.DetectNdefInfo(KNOWN_TAG_ID, ndefInfo);
    ASSERT_FALSE(impl.DetectNdefInfo(UNKNOWN_TAG_ID, ndefInfo));
}

/**
 * @tc.name: IsTagFieldOn001
 * @tc.desc: Test NciTagImplDefault IsTagFieldOn for known and unknown tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, IsTagFieldOn001, TestSize.Level1)
{
    EnsureKnownTagRegistered();
    NciTagImplDefault impl;
    impl.IsTagFieldOn(KNOWN_TAG_ID);
    ASSERT_FALSE(impl.IsTagFieldOn(UNKNOWN_TAG_ID));
}

/**
 * @tc.name: StartFieldOnChecking001
 * @tc.desc: Test NciTagImplDefault StartFieldOnChecking for known and unknown tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, StartFieldOnChecking001, TestSize.Level1)
{
    EnsureKnownTagRegistered();
    NciTagImplDefault impl;
    impl.StartFieldOnChecking(KNOWN_TAG_ID, 0);
    impl.StopFieldChecking();
    impl.StartFieldOnChecking(UNKNOWN_TAG_ID, 0);
    ASSERT_TRUE(impl.GetTagUid(UNKNOWN_TAG_ID) == "");
}

/**
 * @tc.name: StopFieldChecking001
 * @tc.desc: Test NciTagImplDefault StopFieldChecking after a known tag field check starts.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, StopFieldChecking001, TestSize.Level1)
{
    EnsureKnownTagRegistered();
    NciTagImplDefault impl;
    impl.StartFieldOnChecking(KNOWN_TAG_ID, 0);
    impl.StopFieldChecking();
    ASSERT_TRUE(impl.GetTagUid(KNOWN_TAG_ID) == TEST_TAG_UID);
}

/**
 * @tc.name: SetTimeout001
 * @tc.desc: Test NciTagImplDefault SetTimeout for known and unknown tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, SetTimeout001, TestSize.Level1)
{
    EnsureKnownTagRegistered();
    NciTagImplDefault impl;
    impl.SetTimeout(KNOWN_TAG_ID, 1000, static_cast<uint32_t>(KITS::TagTechnology::NFC_A_TECH));
    impl.SetTimeout(UNKNOWN_TAG_ID, 1000, static_cast<uint32_t>(KITS::TagTechnology::NFC_A_TECH));
    ASSERT_TRUE(impl.GetTagUid(KNOWN_TAG_ID) == TEST_TAG_UID);
}

/**
 * @tc.name: GetTimeout001
 * @tc.desc: Test NciTagImplDefault GetTimeout for known and unknown tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, GetTimeout001, TestSize.Level1)
{
    EnsureKnownTagRegistered();
    NciTagImplDefault impl;
    uint32_t timeout = 0xFFFFFFFF;
    impl.GetTimeout(UNKNOWN_TAG_ID, timeout, static_cast<uint32_t>(KITS::TagTechnology::NFC_A_TECH));
    ASSERT_TRUE(timeout == 0xFFFFFFFF);
    impl.GetTimeout(KNOWN_TAG_ID, timeout, static_cast<uint32_t>(KITS::TagTechnology::NFC_A_TECH));
}

/**
 * @tc.name: ResetTimeout001
 * @tc.desc: Test NciTagImplDefault ResetTimeout for known and unknown tag.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, ResetTimeout001, TestSize.Level1)
{
    EnsureKnownTagRegistered();
    NciTagImplDefault impl;
    impl.ResetTimeout(KNOWN_TAG_ID);
    impl.ResetTimeout(UNKNOWN_TAG_ID);
    ASSERT_TRUE(impl.GetTagUid(UNKNOWN_TAG_ID) == "");
}

/**
 * @tc.name: CanMakeReadOnly001
 * @tc.desc: Test NciTagImplDefault CanMakeReadOnly for each forum type.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, CanMakeReadOnly001, TestSize.Level1)
{
    NciTagImplDefault impl;
    ASSERT_TRUE(impl.CanMakeReadOnly(static_cast<uint32_t>(KITS::EmNfcForumType::NFC_FORUM_TYPE_1)));
    ASSERT_TRUE(impl.CanMakeReadOnly(static_cast<uint32_t>(KITS::EmNfcForumType::NFC_FORUM_TYPE_2)));
    ASSERT_FALSE(impl.CanMakeReadOnly(static_cast<uint32_t>(KITS::EmNfcForumType::NFC_FORUM_TYPE_3)));
}

/**
 * @tc.name: IsExtendedLengthApduSupported001
 * @tc.desc: Test NciTagImplDefault IsExtendedLengthApduSupported matches max transceive length.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, IsExtendedLengthApduSupported001, TestSize.Level1)
{
    NciTagImplDefault impl;
    ASSERT_TRUE(impl.IsExtendedLengthApduSupported() == (impl.GetIsoDepMaxTransceiveLength() > 261));
}

/**
 * @tc.name: GetTechMaskFromTechList001
 * @tc.desc: Test NciTagImplDefault GetTechMaskFromTechList delegates to TagNativeImpl.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, GetTechMaskFromTechList001, TestSize.Level1)
{
    NciTagImplDefault impl;
    std::vector<uint32_t> discTech {
        static_cast<uint32_t>(KITS::TagTechnology::NFC_A_TECH),
        static_cast<uint32_t>(KITS::TagTechnology::NFC_B_TECH),
        static_cast<uint32_t>(KITS::TagTechnology::NFC_F_TECH),
        static_cast<uint32_t>(KITS::TagTechnology::NFC_V_TECH),
        static_cast<uint32_t>(KITS::TagTechnology::NFC_SKIP_NDEF_CHECK_TECH),
    };
    ASSERT_TRUE(impl.GetTechMaskFromTechList(discTech) ==
        TagNativeImpl::GetInstance().GetTechMaskFromTechList(discTech));
}

/**
 * @tc.name: VendorApis001
 * @tc.desc: Test NciTagImplDefault vendor default implementations.
 * @tc.type: FUNC
 */
HWTEST_F(NciTagImplDefaultTest, VendorApis001, TestSize.Level1)
{
    NciTagImplDefault impl;
    std::vector<std::string> harPackages;
    std::string vendorPackage;
    ASSERT_FALSE(impl.VendorParseHarPackage(harPackages, "uri", vendorPackage));
    ASSERT_TRUE(impl.GetVendorInfo(0) == "");
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
