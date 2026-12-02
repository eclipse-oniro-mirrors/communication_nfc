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

#include "barcode_tag.h"
#include "nfc_sdk_common.h"
#include "taginfo.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC::KITS;

class BarcodeTagTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();

public:
    static constexpr const char *TEST_UID = "0102";
    static constexpr int TEST_DISC_ID = 1;
    std::shared_ptr<TagInfo> barcodeTagInfo_;
};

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
    std::vector<int> tagTechList;
    tagTechList.push_back(static_cast<int>(TagTechnology::NFC_BARCODE));
    std::vector<AppExecFwk::PacMap> tagTechExtras;
    tagTechExtras.push_back(AppExecFwk::PacMap());
    std::string tagUid = TEST_UID;
    barcodeTagInfo_ = std::make_shared<TagInfo>(tagTechList, tagTechExtras, tagUid, TEST_DISC_ID, nullptr);
}

void BarcodeTagTest::TearDown()
{
    std::cout << " TearDown BarcodeTagTest." << std::endl;
    barcodeTagInfo_ = nullptr;
}

/**
 * @tc.name: GetTag001
 * @tc.desc: Test BarcodeTag GetTag with expired weak_ptr, hits tag nullptr branch.
 * @tc.type: FUNC
 */
HWTEST_F(BarcodeTagTest, GetTag001, TestSize.Level1)
{
    std::weak_ptr<TagInfo> emptyTag;
    std::shared_ptr<BarcodeTag> barcode = BarcodeTag::GetTag(emptyTag);
    ASSERT_TRUE(barcode == nullptr);
}

/**
 * @tc.name: GetTag002
 * @tc.desc: Test BarcodeTag GetTag with tag not supporting barcode, hits no matched technology branch.
 * @tc.type: FUNC
 */
HWTEST_F(BarcodeTagTest, GetTag002, TestSize.Level1)
{
    std::vector<int> tagTechList;
    tagTechList.push_back(static_cast<int>(TagTechnology::NFC_A_TECH));
    std::vector<AppExecFwk::PacMap> tagTechExtras;
    tagTechExtras.push_back(AppExecFwk::PacMap());
    std::string tagUid = TEST_UID;
    std::shared_ptr<TagInfo> tagInfo =
        std::make_shared<TagInfo>(tagTechList, tagTechExtras, tagUid, TEST_DISC_ID, nullptr);
    std::shared_ptr<BarcodeTag> barcode = BarcodeTag::GetTag(tagInfo);
    ASSERT_TRUE(barcode == nullptr);
}

/**
 * @tc.name: GetTag003
 * @tc.desc: Test BarcodeTag GetTag with barcode technology supported, hits success branch.
 * @tc.type: FUNC
 */
HWTEST_F(BarcodeTagTest, GetTag003, TestSize.Level1)
{
    std::shared_ptr<BarcodeTag> barcode = BarcodeTag::GetTag(barcodeTagInfo_);
    ASSERT_TRUE(barcode != nullptr);
}

/**
 * @tc.name: GetBarcode001
 * @tc.desc: Test BarcodeTag GetBarcode returns tag uid.
 * @tc.type: FUNC
 */
HWTEST_F(BarcodeTagTest, GetBarcode001, TestSize.Level1)
{
    std::shared_ptr<BarcodeTag> barcode = BarcodeTag::GetTag(barcodeTagInfo_);
    std::string barcodeData = barcode->GetBarcode();
    ASSERT_TRUE(barcodeData == TEST_UID);
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
