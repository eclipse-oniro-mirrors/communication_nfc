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

#include "nfa_api.h"
#include "nfc_sdk_common.h"
#include "tag_host.h"
#include "tag_native_impl.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class TestTagListener : public NCI::INciTagInterface::ITagListener {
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

class TagNativeImplTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();

    static std::shared_ptr<NCI::TagHost> CreateTagHost();
};

std::shared_ptr<NCI::TagHost> TagNativeImplTest::CreateTagHost()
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

void TagNativeImplTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase TagNativeImplTest." << std::endl;
}

void TagNativeImplTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase TagNativeImplTest." << std::endl;
}

void TagNativeImplTest::SetUp()
{
    std::cout << " SetUp TagNativeImplTest." << std::endl;
}

void TagNativeImplTest::TearDown()
{
    std::cout << " TearDown TagNativeImplTest." << std::endl;
}

/**
 * @tc.name: GetInstance001
 * @tc.desc: Test TagNativeImpl GetInstance return same singleton.
 * @tc.type: FUNC
 */
HWTEST_F(TagNativeImplTest, GetInstance001, TestSize.Level1)
{
    NCI::TagNativeImpl &instance = NCI::TagNativeImpl::GetInstance();
    NCI::TagNativeImpl &instance2 = NCI::TagNativeImpl::GetInstance();
    ASSERT_TRUE(&instance == &instance2);
}

/**
 * @tc.name: GetTag001
 * @tc.desc: Test TagNativeImpl GetTag with unknown tag disc id.
 * @tc.type: FUNC
 */
HWTEST_F(TagNativeImplTest, GetTag001, TestSize.Level1)
{
    std::weak_ptr<NCI::TagHost> tagHost = NCI::TagNativeImpl::GetInstance().GetTag(999);
    ASSERT_TRUE(tagHost.lock() == nullptr);
}

/**
 * @tc.name: SetTagListener001
 * @tc.desc: Test TagNativeImpl SetTagListener with nullptr listener.
 * @tc.type: FUNC
 */
HWTEST_F(TagNativeImplTest, SetTagListener001, TestSize.Level1)
{
    NCI::TagNativeImpl::GetInstance().SetTagListener(nullptr);
    std::shared_ptr<NCI::TagHost> tagHost = CreateTagHost();
    NCI::TagNativeImpl::GetInstance().OnTagDiscovered(99, tagHost);
    std::weak_ptr<NCI::TagHost> tagHostStored = NCI::TagNativeImpl::GetInstance().GetTag(99);
    ASSERT_TRUE(tagHostStored.lock() == nullptr);
}

/**
 * @tc.name: OnTagDiscovered001
 * @tc.desc: Test TagNativeImpl OnTagDiscovered store tag host and notify listener.
 * @tc.type: FUNC
 */
HWTEST_F(TagNativeImplTest, OnTagDiscovered001, TestSize.Level1)
{
    std::shared_ptr<TestTagListener> tagListener = std::make_shared<TestTagListener>();
    NCI::TagNativeImpl::GetInstance().SetTagListener(tagListener);
    std::shared_ptr<NCI::TagHost> tagHost = CreateTagHost();
    NCI::TagNativeImpl::GetInstance().OnTagDiscovered(88, tagHost);
    ASSERT_TRUE(tagListener->discovered_ == true);
    std::weak_ptr<NCI::TagHost> tagHostStored = NCI::TagNativeImpl::GetInstance().GetTag(88);
    ASSERT_TRUE(tagHostStored.lock() == tagHost);
}

/**
 * @tc.name: OnTagLost001
 * @tc.desc: Test TagNativeImpl OnTagLost erase tag host and notify listener.
 * @tc.type: FUNC
 */
HWTEST_F(TagNativeImplTest, OnTagLost001, TestSize.Level1)
{
    std::shared_ptr<TestTagListener> tagListener = std::make_shared<TestTagListener>();
    NCI::TagNativeImpl::GetInstance().SetTagListener(tagListener);
    std::shared_ptr<NCI::TagHost> tagHost = CreateTagHost();
    NCI::TagNativeImpl::GetInstance().OnTagDiscovered(87, tagHost);
    NCI::TagNativeImpl::GetInstance().OnTagLost(87);
    ASSERT_TRUE(tagListener->lost_ == true);
    std::weak_ptr<NCI::TagHost> tagHostStored = NCI::TagNativeImpl::GetInstance().GetTag(87);
    ASSERT_TRUE(tagHostStored.lock() == nullptr);
}

/**
 * @tc.name: OnTagLost002
 * @tc.desc: Test TagNativeImpl OnTagLost with nullptr listener.
 * @tc.type: FUNC
 */
HWTEST_F(TagNativeImplTest, OnTagLost002, TestSize.Level1)
{
    NCI::TagNativeImpl::GetInstance().SetTagListener(nullptr);
    NCI::TagNativeImpl::GetInstance().OnTagLost(98);
    std::weak_ptr<NCI::TagHost> tagHostStored = NCI::TagNativeImpl::GetInstance().GetTag(98);
    ASSERT_TRUE(tagHostStored.lock() == nullptr);
}

/**
 * @tc.name: CanMakeReadOnly001
 * @tc.desc: Test TagNativeImpl CanMakeReadOnly with type 1 and type 2.
 * @tc.type: FUNC
 */
HWTEST_F(TagNativeImplTest, CanMakeReadOnly001, TestSize.Level1)
{
    bool type1 = NCI::TagNativeImpl::GetInstance().CanMakeReadOnly(
        static_cast<uint32_t>(KITS::EmNfcForumType::NFC_FORUM_TYPE_1));
    bool type2 = NCI::TagNativeImpl::GetInstance().CanMakeReadOnly(
        static_cast<uint32_t>(KITS::EmNfcForumType::NFC_FORUM_TYPE_2));
    ASSERT_TRUE(type1 == true);
    ASSERT_TRUE(type2 == true);
}

/**
 * @tc.name: CanMakeReadOnly002
 * @tc.desc: Test TagNativeImpl CanMakeReadOnly with type 4.
 * @tc.type: FUNC
 */
HWTEST_F(TagNativeImplTest, CanMakeReadOnly002, TestSize.Level1)
{
    bool type4 = NCI::TagNativeImpl::GetInstance().CanMakeReadOnly(
        static_cast<uint32_t>(KITS::EmNfcForumType::NFC_FORUM_TYPE_4));
    ASSERT_TRUE(type4 == false);
}

/**
 * @tc.name: GetTechMaskFromTechList001
 * @tc.desc: Test TagNativeImpl GetTechMaskFromTechList with abfv tech list.
 * @tc.type: FUNC
 */
HWTEST_F(TagNativeImplTest, GetTechMaskFromTechList001, TestSize.Level1)
{
    std::vector<uint32_t> discTech;
    discTech.push_back(static_cast<uint32_t>(KITS::TagTechnology::NFC_A_TECH));
    discTech.push_back(static_cast<uint32_t>(KITS::TagTechnology::NFC_B_TECH));
    discTech.push_back(static_cast<uint32_t>(KITS::TagTechnology::NFC_F_TECH));
    discTech.push_back(static_cast<uint32_t>(KITS::TagTechnology::NFC_V_TECH));
    uint16_t techMask = NCI::TagNativeImpl::GetInstance().GetTechMaskFromTechList(discTech);
    uint16_t expectedMask = NFA_TECHNOLOGY_MASK_A | NFA_TECHNOLOGY_MASK_B | NFA_TECHNOLOGY_MASK_F |
        NFA_TECHNOLOGY_MASK_V;
    ASSERT_TRUE(techMask == expectedMask);
}

/**
 * @tc.name: GetTechMaskFromTechList002
 * @tc.desc: Test TagNativeImpl GetTechMaskFromTechList with unknown tech.
 * @tc.type: FUNC
 */
HWTEST_F(TagNativeImplTest, GetTechMaskFromTechList002, TestSize.Level1)
{
    std::vector<uint32_t> discTech;
    discTech.push_back(999);
    uint16_t techMask = NCI::TagNativeImpl::GetInstance().GetTechMaskFromTechList(discTech);
    ASSERT_TRUE(techMask == 0);
}

/**
 * @tc.name: IsExtendedLengthApduSupported001
 * @tc.desc: Test TagNativeImpl IsExtendedLengthApduSupported with max frame length.
 * @tc.type: FUNC
 */
HWTEST_F(TagNativeImplTest, IsExtendedLengthApduSupported001, TestSize.Level1)
{
    bool supported = NCI::TagNativeImpl::GetInstance().IsExtendedLengthApduSupported(261);
    ASSERT_TRUE(supported == false);
}

/**
 * @tc.name: IsExtendedLengthApduSupported002
 * @tc.desc: Test TagNativeImpl IsExtendedLengthApduSupported with extended length.
 * @tc.type: FUNC
 */
HWTEST_F(TagNativeImplTest, IsExtendedLengthApduSupported002, TestSize.Level1)
{
    bool supported = NCI::TagNativeImpl::GetInstance().IsExtendedLengthApduSupported(262);
    ASSERT_TRUE(supported == true);
}
}
}
}
