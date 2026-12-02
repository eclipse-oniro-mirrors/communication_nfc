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
#include "nfa_api.h"
#include "nfc_sdk_common.h"
#include "tag_host.h"
#include "tag_native_impl.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC::NCI;

namespace {
constexpr uint32_t NO_LISTENER_TAG_ID = 0x7001;
constexpr uint32_t DISC_LOST_TAG_ID = 0x7002;
constexpr uint32_t ABSENT_TAG_ID = 0x7777;

class TagNativeListenerMock : public INciTagInterface::ITagListener {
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

std::shared_ptr<TagHost> BuildTagHost()
{
    std::vector<int> techList {1, 2, 3};
    std::vector<uint32_t> discIdList {0, 1, 2};
    std::vector<uint32_t> protocols {0x04};
    std::string uid = "AABBCCDD";
    std::vector<std::string> pollBytes {"00", "01", "02"};
    std::vector<std::string> actBytes = pollBytes;
    return std::make_shared<TagHost>(techList, discIdList, protocols, uid, pollBytes, actBytes, 0);
}
} // namespace

class TagNativeImplTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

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
 * @tc.name: GetTagAbsent001
 * @tc.desc: Test TagNativeImpl GetTag when the tag is absent.
 * @tc.type: FUNC
 */
HWTEST_F(TagNativeImplTest, GetTagAbsent001, TestSize.Level1)
{
    TagNativeImpl::GetInstance().SetTagListener(std::weak_ptr<INciTagInterface::ITagListener>());
    ASSERT_TRUE(TagNativeImpl::GetInstance().GetTag(ABSENT_TAG_ID).lock() == nullptr);
}

/**
 * @tc.name: OnTagDiscoveredNoListener001
 * @tc.desc: Test TagNativeImpl OnTagDiscovered without a listener.
 * @tc.type: FUNC
 */
HWTEST_F(TagNativeImplTest, OnTagDiscoveredNoListener001, TestSize.Level1)
{
    TagNativeImpl::GetInstance().SetTagListener(std::weak_ptr<INciTagInterface::ITagListener>());
    std::shared_ptr<TagHost> host = BuildTagHost();
    TagNativeImpl::GetInstance().OnTagDiscovered(NO_LISTENER_TAG_ID, host);
    ASSERT_TRUE(TagNativeImpl::GetInstance().GetTag(NO_LISTENER_TAG_ID).lock() == nullptr);
}

/**
 * @tc.name: OnTagDiscoveredAndLost001
 * @tc.desc: Test TagNativeImpl OnTagDiscovered and OnTagLost with a listener.
 * @tc.type: FUNC
 */
HWTEST_F(TagNativeImplTest, OnTagDiscoveredAndLost001, TestSize.Level1)
{
    std::shared_ptr<TagNativeListenerMock> listener = std::make_shared<TagNativeListenerMock>();
    TagNativeImpl::GetInstance().SetTagListener(listener);
    std::shared_ptr<TagHost> host = BuildTagHost();
    TagNativeImpl::GetInstance().OnTagDiscovered(DISC_LOST_TAG_ID, host);
    ASSERT_TRUE(TagNativeImpl::GetInstance().GetTag(DISC_LOST_TAG_ID).lock() == host);
    TagNativeImpl::GetInstance().OnTagLost(DISC_LOST_TAG_ID);
    ASSERT_TRUE(TagNativeImpl::GetInstance().GetTag(DISC_LOST_TAG_ID).lock() == nullptr);
    TagNativeImpl::GetInstance().SetTagListener(std::weak_ptr<INciTagInterface::ITagListener>());
    TagNativeImpl::GetInstance().OnTagLost(DISC_LOST_TAG_ID);
    ASSERT_TRUE(listener->discovered_ == 1);
}

/**
 * @tc.name: CanMakeReadOnly001
 * @tc.desc: Test TagNativeImpl CanMakeReadOnly for forum types.
 * @tc.type: FUNC
 */
HWTEST_F(TagNativeImplTest, CanMakeReadOnly001, TestSize.Level1)
{
    ASSERT_TRUE(TagNativeImpl::GetInstance().CanMakeReadOnly(
        static_cast<uint32_t>(KITS::EmNfcForumType::NFC_FORUM_TYPE_1)));
    ASSERT_TRUE(TagNativeImpl::GetInstance().CanMakeReadOnly(
        static_cast<uint32_t>(KITS::EmNfcForumType::NFC_FORUM_TYPE_2)));
    ASSERT_FALSE(TagNativeImpl::GetInstance().CanMakeReadOnly(
        static_cast<uint32_t>(KITS::EmNfcForumType::NFC_FORUM_TYPE_4)));
}

/**
 * @tc.name: GetTechMaskFromTechList001
 * @tc.desc: Test TagNativeImpl GetTechMaskFromTechList builds all supported masks.
 * @tc.type: FUNC
 */
HWTEST_F(TagNativeImplTest, GetTechMaskFromTechList001, TestSize.Level1)
{
    std::vector<uint32_t> discTech {
        static_cast<uint32_t>(KITS::TagTechnology::NFC_A_TECH),
        static_cast<uint32_t>(KITS::TagTechnology::NFC_B_TECH),
        static_cast<uint32_t>(KITS::TagTechnology::NFC_F_TECH),
        static_cast<uint32_t>(KITS::TagTechnology::NFC_V_TECH),
        static_cast<uint32_t>(KITS::TagTechnology::NFC_SKIP_NDEF_CHECK_TECH),
        static_cast<uint32_t>(KITS::TagTechnology::NFC_INVALID_TECH),
    };
    uint16_t expected = NFA_TECHNOLOGY_MASK_A | NFA_TECHNOLOGY_MASK_B | NFA_TECHNOLOGY_MASK_F |
        NFA_TECHNOLOGY_MASK_V | KITS::SKIP_NDEF_CHECK_TECH_MASK;
    ASSERT_TRUE(TagNativeImpl::GetInstance().GetTechMaskFromTechList(discTech) == expected);
}

/**
 * @tc.name: GetIsoDepMaxTransceiveLength001
 * @tc.desc: Test TagNativeImpl GetIsoDepMaxTransceiveLength returns a positive value.
 * @tc.type: FUNC
 */
HWTEST_F(TagNativeImplTest, GetIsoDepMaxTransceiveLength001, TestSize.Level1)
{
    ASSERT_TRUE(TagNativeImpl::GetInstance().GetIsoDepMaxTransceiveLength() > 0);
}

/**
 * @tc.name: IsExtendedLengthApduSupported001
 * @tc.desc: Test TagNativeImpl IsExtendedLengthApduSupported at the frame boundary.
 * @tc.type: FUNC
 */
HWTEST_F(TagNativeImplTest, IsExtendedLengthApduSupported001, TestSize.Level1)
{
    ASSERT_FALSE(TagNativeImpl::GetInstance().IsExtendedLengthApduSupported(261));
    ASSERT_TRUE(TagNativeImpl::GetInstance().IsExtendedLengthApduSupported(262));
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
