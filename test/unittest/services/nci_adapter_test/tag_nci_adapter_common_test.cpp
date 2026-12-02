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

#include "tag_nci_adapter_common.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC::NCI;

class TagNciAdapterCommonTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void TagNciAdapterCommonTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase TagNciAdapterCommonTest." << std::endl;
}

void TagNciAdapterCommonTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase TagNciAdapterCommonTest." << std::endl;
}

void TagNciAdapterCommonTest::SetUp()
{
    std::cout << " SetUp TagNciAdapterCommonTest." << std::endl;
}

void TagNciAdapterCommonTest::TearDown()
{
    std::cout << " TearDown TagNciAdapterCommonTest." << std::endl;
}

/**
 * @tc.name: ResetTimeout001
 * @tc.desc: Test TagNciAdapterCommon ResetTimeout restores the default timeouts.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterCommonTest, ResetTimeout001, TestSize.Level1)
{
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();
    common.ResetTimeout();
    ASSERT_TRUE(common.technologyTimeoutsTable_[TagNciAdapterCommon::TARGET_TYPE_ISO14443_3A] == 618);
    ASSERT_TRUE(common.technologyTimeoutsTable_[TagNciAdapterCommon::TARGET_TYPE_ISO14443_3B] == 1000);
    ASSERT_TRUE(common.technologyTimeoutsTable_[TagNciAdapterCommon::TARGET_TYPE_ISO14443_4] == 618);
    ASSERT_TRUE(common.technologyTimeoutsTable_[TagNciAdapterCommon::TARGET_TYPE_FELICA] == 255);
    ASSERT_TRUE(common.technologyTimeoutsTable_[TagNciAdapterCommon::TARGET_TYPE_V] == 1000);
    ASSERT_TRUE(common.technologyTimeoutsTable_[TagNciAdapterCommon::TARGET_TYPE_NDEF] == 1000);
    ASSERT_TRUE(common.technologyTimeoutsTable_[TagNciAdapterCommon::TARGET_TYPE_NDEF_FORMATABLE] == 1000);
    ASSERT_TRUE(common.technologyTimeoutsTable_[TagNciAdapterCommon::TARGET_TYPE_MIFARE_CLASSIC] == 618);
    ASSERT_TRUE(common.technologyTimeoutsTable_[TagNciAdapterCommon::TARGET_TYPE_MIFARE_UL] == 618);
}

/**
 * @tc.name: ResetTag001
 * @tc.desc: Test TagNciAdapterCommon ResetTag clears tag data and flags.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterCommonTest, ResetTag001, TestSize.Level1)
{
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();
    common.tagTechList_.push_back(1);
    common.tagRfDiscIdList_.push_back(2);
    common.tagRfProtocols_.push_back(3);
    common.tagPollBytes_.push_back("00");
    common.tagActivatedBytes_.push_back("01");
    common.multiTagDiscId_.push_back(4);
    common.multiTagDiscProtocol_.push_back(5);
    common.techListIndex_ = 5;
    common.discNtfIndex_ = 7;
    common.connectedProtocol_ = 0x99;
    common.isFelicaLite_ = true;
    common.isMifareUltralight_ = true;
    common.isMifareDESFire_ = true;
    common.isMultiTag_ = true;

    common.ResetTag();

    ASSERT_TRUE(common.tagTechList_.empty());
    ASSERT_TRUE(common.tagRfDiscIdList_.empty());
    ASSERT_TRUE(common.tagRfProtocols_.empty());
    ASSERT_TRUE(common.tagPollBytes_.empty());
    ASSERT_TRUE(common.tagActivatedBytes_.empty());
    ASSERT_TRUE(common.multiTagDiscId_.empty());
    ASSERT_TRUE(common.multiTagDiscProtocol_.empty());
    ASSERT_TRUE(common.techListIndex_ == 0);
    ASSERT_TRUE(common.discNtfIndex_ == 0);
    ASSERT_TRUE(common.connectedProtocol_ == NCI_PROTOCOL_UNKNOWN);
    ASSERT_FALSE(common.isFelicaLite_);
    ASSERT_FALSE(common.isMifareUltralight_);
    ASSERT_FALSE(common.isMifareDESFire_);
    ASSERT_FALSE(common.isMultiTag_);
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
