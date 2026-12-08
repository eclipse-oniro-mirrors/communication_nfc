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

#include "barcode_tag.h"
#include "nfc_sdk_common.h"
#include "taginfo.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class BarcodeTagTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();

    static std::shared_ptr<KITS::TagInfo> CreateTagInfo(bool withBarcodeTech);
};

std::shared_ptr<KITS::TagInfo> BarcodeTagTest::CreateTagInfo(bool withBarcodeTech)
{
    std::vector<int> tagTechList;
    tagTechList.push_back(static_cast<int>(KITS::TagTechnology::NFC_A_TECH));
    if (withBarcodeTech) {
        tagTechList.push_back(static_cast<int>(KITS::TagTechnology::NFC_BARCODE));
    }
    std::vector<AppExecFwk::PacMap> tagTechExtras;
    AppExecFwk::PacMap tagTechExtrasData;
    AppExecFwk::PacMap barcodeExtrasData;
    tagTechExtras.push_back(tagTechExtrasData);
    tagTechExtras.push_back(barcodeExtrasData);
    std::string tagUid = "04A2B3C4";
    int tagRfDiscId = 1;
    return std::make_shared<KITS::TagInfo>(tagTechList, tagTechExtras, tagUid, tagRfDiscId, nullptr);
}

void BarcodeTagTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase BarcodeTagTest." << std::endl;
}

void BarcodeTagTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase BarcodeTagTest." << std::endl;
}

void BarcodeTagTest::SetUp()
{
    std::cout << " SetUp BarcodeTagTest." << std::endl;
}

void BarcodeTagTest::TearDown()
{
    std::cout << " TearDown BarcodeTagTest." << std::endl;
}

/**
 * @tc.name: GetTag001
 * @tc.desc: Test BarcodeTag GetTag with empty tag info.
 * @tc.type: FUNC
 */
HWTEST_F(BarcodeTagTest, GetTag001, TestSize.Level1)
{
    std::weak_ptr<KITS::TagInfo> tagInfo;
    std::shared_ptr<KITS::BarcodeTag> barcodeTag = KITS::BarcodeTag::GetTag(tagInfo);
    ASSERT_TRUE(barcodeTag == nullptr);
}

/**
 * @tc.name: GetTag002
 * @tc.desc: Test BarcodeTag GetTag without barcode technology.
 * @tc.type: FUNC
 */
HWTEST_F(BarcodeTagTest, GetTag002, TestSize.Level1)
{
    std::shared_ptr<KITS::TagInfo> tagInfo = CreateTagInfo(false);
    std::shared_ptr<KITS::BarcodeTag> barcodeTag = KITS::BarcodeTag::GetTag(tagInfo);
    ASSERT_TRUE(barcodeTag == nullptr);
}

/**
 * @tc.name: GetTag003
 * @tc.desc: Test BarcodeTag GetTag with barcode technology.
 * @tc.type: FUNC
 */
HWTEST_F(BarcodeTagTest, GetTag003, TestSize.Level1)
{
    std::shared_ptr<KITS::TagInfo> tagInfo = CreateTagInfo(true);
    std::shared_ptr<KITS::BarcodeTag> barcodeTag = KITS::BarcodeTag::GetTag(tagInfo);
    ASSERT_TRUE(barcodeTag != nullptr);
}

/**
 * @tc.name: GetBarcode001
 * @tc.desc: Test BarcodeTag GetBarcode return tag uid.
 * @tc.type: FUNC
 */
HWTEST_F(BarcodeTagTest, GetBarcode001, TestSize.Level1)
{
    std::shared_ptr<KITS::TagInfo> tagInfo = CreateTagInfo(true);
    std::shared_ptr<KITS::BarcodeTag> barcodeTag = KITS::BarcodeTag::GetTag(tagInfo);
    ASSERT_TRUE(barcodeTag != nullptr);
    std::string barcode = barcodeTag->GetBarcode();
    ASSERT_TRUE(barcode == "04A2B3C4");
}
}
}
}
