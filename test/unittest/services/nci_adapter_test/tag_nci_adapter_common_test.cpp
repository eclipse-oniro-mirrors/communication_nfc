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

#include "nfc_brcm_defs.h"
#include "tag_nci_adapter_common.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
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
 * @tc.name: GetInstance001
 * @tc.desc: Test TagNciAdapterCommon GetInstance return same singleton.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterCommonTest, GetInstance001, TestSize.Level1)
{
    NCI::TagNciAdapterCommon &instance = NCI::TagNciAdapterCommon::GetInstance();
    NCI::TagNciAdapterCommon &instance2 = NCI::TagNciAdapterCommon::GetInstance();
    ASSERT_TRUE(&instance == &instance2);
}

/**
 * @tc.name: ResetTimeout001
 * @tc.desc: Test TagNciAdapterCommon ResetTimeout restore default technology timeouts.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterCommonTest, ResetTimeout001, TestSize.Level1)
{
    NCI::TagNciAdapterCommon &instance = NCI::TagNciAdapterCommon::GetInstance();
    instance.technologyTimeoutsTable_[NCI::TagNciAdapterCommon::TARGET_TYPE_ISO14443_3A] = 1;
    instance.technologyTimeoutsTable_[NCI::TagNciAdapterCommon::TARGET_TYPE_NDEF] = 2;
    instance.ResetTimeout();
    ASSERT_TRUE(instance.technologyTimeoutsTable_[NCI::TagNciAdapterCommon::TARGET_TYPE_ISO14443_3A] == 618);
    ASSERT_TRUE(instance.technologyTimeoutsTable_[NCI::TagNciAdapterCommon::TARGET_TYPE_ISO14443_3B] == 1000);
    ASSERT_TRUE(instance.technologyTimeoutsTable_[NCI::TagNciAdapterCommon::TARGET_TYPE_ISO14443_4] == 618);
    ASSERT_TRUE(instance.technologyTimeoutsTable_[NCI::TagNciAdapterCommon::TARGET_TYPE_FELICA] == 255);
    ASSERT_TRUE(instance.technologyTimeoutsTable_[NCI::TagNciAdapterCommon::TARGET_TYPE_V] == 1000);
    ASSERT_TRUE(instance.technologyTimeoutsTable_[NCI::TagNciAdapterCommon::TARGET_TYPE_NDEF] == 1000);
    ASSERT_TRUE(instance.technologyTimeoutsTable_[NCI::TagNciAdapterCommon::TARGET_TYPE_NDEF_FORMATABLE] == 1000);
    ASSERT_TRUE(instance.technologyTimeoutsTable_[NCI::TagNciAdapterCommon::TARGET_TYPE_MIFARE_CLASSIC] == 618);
    ASSERT_TRUE(instance.technologyTimeoutsTable_[NCI::TagNciAdapterCommon::TARGET_TYPE_MIFARE_UL] == 618);
}

/**
 * @tc.name: ResetTag001
 * @tc.desc: Test TagNciAdapterCommon ResetTag clear tag data flags and timeouts.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterCommonTest, ResetTag001, TestSize.Level1)
{
    NCI::TagNciAdapterCommon &instance = NCI::TagNciAdapterCommon::GetInstance();
    instance.tagTechList_.push_back(1);
    instance.tagRfDiscIdList_.push_back(2);
    instance.tagRfProtocols_.push_back(3);
    instance.tagPollBytes_.push_back("00");
    instance.tagActivatedBytes_.push_back("01");
    instance.multiTagDiscId_.push_back(4);
    instance.multiTagDiscProtocol_.push_back(5);
    instance.techListIndex_ = 5;
    instance.multiTagTmpTechIdx_ = 6;
    instance.discRstEvtNum_ = 7;
    instance.discNtfIndex_ = 8;
    instance.selectedTagIdx_ = 9;
    instance.connectedProtocol_ = 0x99;
    instance.isFelicaLite_ = true;
    instance.isMifareUltralight_ = true;
    instance.isMifareDESFire_ = true;
    instance.isMultiTag_ = true;
    instance.ResetTag();
    ASSERT_TRUE(instance.tagTechList_.empty() == true);
    ASSERT_TRUE(instance.tagRfDiscIdList_.empty() == true);
    ASSERT_TRUE(instance.tagRfProtocols_.empty() == true);
    ASSERT_TRUE(instance.tagPollBytes_.empty() == true);
    ASSERT_TRUE(instance.tagActivatedBytes_.empty() == true);
    ASSERT_TRUE(instance.multiTagDiscId_.empty() == true);
    ASSERT_TRUE(instance.multiTagDiscProtocol_.empty() == true);
    ASSERT_TRUE(instance.techListIndex_ == 0);
    ASSERT_TRUE(instance.multiTagTmpTechIdx_ == 0);
    ASSERT_TRUE(instance.discRstEvtNum_ == 0);
    ASSERT_TRUE(instance.discNtfIndex_ == 0);
    ASSERT_TRUE(instance.selectedTagIdx_ == 0);
    ASSERT_TRUE(instance.connectedProtocol_ == NCI_PROTOCOL_UNKNOWN);
    ASSERT_TRUE(instance.isFelicaLite_ == false);
    ASSERT_TRUE(instance.isMifareUltralight_ == false);
    ASSERT_TRUE(instance.isMifareDESFire_ == false);
    ASSERT_TRUE(instance.isMultiTag_ == false);
    ASSERT_TRUE(instance.technologyTimeoutsTable_[NCI::TagNciAdapterCommon::TARGET_TYPE_ISO14443_3A] == 618);
}

/**
 * @tc.name: ClearMultiMFCTagState001
 * @tc.desc: Test TagNciAdapterCommon ClearMultiMFCTagState reset mfc multi proto flags.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterCommonTest, ClearMultiMFCTagState001, TestSize.Level1)
{
    NCI::TagNciAdapterCommon &instance = NCI::TagNciAdapterCommon::GetInstance();
    instance.isSkipNdefRead_ = true;
    instance.isMultiProtoMFC_ = true;
    instance.lastTagFoundTime_ = 123456;
    instance.ClearMultiMFCTagState();
    ASSERT_TRUE(instance.isSkipNdefRead_ == false);
    ASSERT_TRUE(instance.isMultiProtoMFC_ == false);
    ASSERT_TRUE(instance.lastTagFoundTime_ == 0);
}
}
}
}
