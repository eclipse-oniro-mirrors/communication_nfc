/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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
#define private public
#define protected public

#include <gtest/gtest.h>
#include <thread>

#include "ndef_bt_data_parser.h"

namespace OHOS {
namespace NFC {
namespace TAG {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class NdefBtDataParserTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void NdefBtDataParserTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NdefBtDataParserTest." << std::endl;
}

void NdefBtDataParserTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NdefBtDataParserTest." << std::endl;
}

void NdefBtDataParserTest::SetUp()
{
    std::cout << " SetUp NdefBtDataParserTest." << std::endl;
}

void NdefBtDataParserTest::TearDown()
{
    std::cout << " TearDown NdefBtDataParserTest." << std::endl;
}

/**
 * @tc.name: CheckBtRecord001
 * @tc.desc: Test NdefBtDataParserTest CheckBtRecord.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, CheckBtRecord001, TestSize.Level1)
{
    std::string msg = "";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->CheckBtRecord(msg);
    ASSERT_TRUE(btData != nullptr);
}

/**
 * @tc.name: CheckBtRecord002
 * @tc.desc: Test NdefBtDataParserTest CheckBtRecord.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, CheckBtRecord002, TestSize.Level1)
{
    std::string msg = "CheckBtRecord";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->CheckBtRecord(msg);
    ASSERT_TRUE(btData != nullptr);
}

/**
 * @tc.name: CheckBtRecord003
 * @tc.desc: Test NdefBtDataParserTest CheckBtRecord.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, CheckBtRecord003, TestSize.Level1)
{
    std::string msg = "D220566170706C69636174696F6E2F766E642E626C7565746F6F74682E65"
                      "702E6F6F625600BE17010E7F04050949435341040D14042C0B030B110C11"
                      "0E111E11001236FF027D0320010240005A45303031810800113000190103"
                      "021901010101020306047F0E0117BE020E52726364687A5238363739393532";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->CheckBtRecord(msg);
    ASSERT_TRUE(btData != nullptr);
}

/**
 * @tc.name: CheckBtRecord0003
 * @tc.desc: Test NdefBtDataParserTest CheckBtRecord.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, CheckBtRecord0003, TestSize.Level1)
{
    std::string msg = "D220566170706C69636174696F6E2F766E642E626C7565746F6F74682E65"
                      "702E6F6F625600BE17010E7F04050949435341040D14042C0B030B110C11"
                      "0E111E11001236FF027D0320010240005A45303031810800113000190103"
                      "021901010101020306047F0E0117BE020E52726364687A5238363739393532";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->CheckBtRecord(msg);
    ASSERT_TRUE(btData != nullptr);
}

/**
 * @tc.name: CheckBtRecord0004
 * @tc.desc: Test NdefBtDataParserTest CheckBtRecord.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, CheckBtRecord0004, TestSize.Level1)
{
    std::string msg = "D220566170706C69636174696F6E2F766E642E626C7565746F6F74682E65"
                      "702E6F6F625600";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->CheckBtRecord(msg);
    ASSERT_TRUE(btData != nullptr);
}

/**
 * @tc.name: CheckBtRecord0005
 * @tc.desc: Test NdefBtDataParserTest CheckBtRecord.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, CheckBtRecord0005, TestSize.Level1)
{
    std::string msg = "D220566170706C69636174696F6E2F766E642E626C7565746F6F74682E65"
                      "702E6F6F625600BE17010E7F04000849435341040D14042C0B030B110C11"
                      "0E111E11001236FF027D0320010240005A45303031810800113000190103"
                      "021901010101020306047F0E0117BE020E52726364687A5238363739393532";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->CheckBtRecord(msg);
    ASSERT_TRUE(btData != nullptr);
}

/**
 * @tc.name: CheckBtRecord0006
 * @tc.desc: Test NdefBtDataParserTest CheckBtRecord.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, CheckBtRecord0006, TestSize.Level1)
{
    std::string msg = "D220566170706C69636174696F6E2F766E642E626C7565746F6F74682E65"
                      "702E6F6F625600BE17010E7F04050849435341040D14042C0B030B110C11"
                      "0E111E11001236FF027D0320010240005A45303031810800113000190103"
                      "021901010101020306047F0E0117BE020E52726364687A5238363739393532";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->CheckBtRecord(msg);
    ASSERT_TRUE(btData != nullptr);
}

/**
 * @tc.name: CheckBtRecord0007
 * @tc.desc: Test NdefBtDataParserTest CheckBtRecord.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, CheckBtRecord0007, TestSize.Level1)
{
    std::string msg = "D220566170706C69636174696F6E2F766E642E626C7565746F6F74682E65"
                      "702E6F6F625600BE17010E7F04000949435341040D14042C0B030B110C11"
                      "0E111E11001236FF027D0320010240005A45303031810800113000190103"
                      "021901010101020306047F0E0117BE020E52726364687A5238363739393532";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->CheckBtRecord(msg);
    ASSERT_TRUE(btData != nullptr);
}

/**
 * @tc.name: CheckBtRecord0008
 * @tc.desc: Test NdefBtDataParserTest CheckBtRecord.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, CheckBtRecord0008, TestSize.Level1)
{
    std::string msg = "D220566170706C69636174696F6E2F766E642E626C7565746F6F74682E65"
                      "702E6F6F625600BE17010E7F04000049435341040D14042C0B030B110C11"
                      "0E111E11001236FF027D0320010240005A45303031810800113000190103"
                      "021901010101020306047F0E0117BE020E52726364687A5238363739393532";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->CheckBtRecord(msg);
    ASSERT_TRUE(btData != nullptr);
}

/**
 * @tc.name: CheckBtRecord0009
 * @tc.desc: Test NdefBtDataParserTest CheckBtRecord.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, CheckBtRecord0009, TestSize.Level1)
{
    std::string msg = "D220566170706C69636174696F6E2F766E642E626C7565746F6F74682E65"
                      "702E6F6F625600BE17010E7F04010049435341040D14042C0B030B110C11"
                      "0E111E11001236FF027D0320010240005A45303031810800113000190103"
                      "021901010101020306047F0E0117BE020E52726364687A5238363739393532";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->CheckBtRecord(msg);
    ASSERT_TRUE(btData != nullptr);
}

/**
 * @tc.name: CheckBtRecord004
 * @tc.desc: Test NdefBtDataParserTest CheckBtRecord.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, CheckBtRecord004, TestSize.Level1)
{
    std::string msg = "D220566170706C69636174696F6E2F766E642E626C7565746F6F74682E65"
                      "701E6F6F625600BE17010E7F04050949435341040D14042C0B030B110C11"
                      "0E111E11001236FF027D0320010240005A45303031810800113000190103"
                      "021901010101020306047F0E0117BE020E52726364687A5238363739393532";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->CheckBtRecord(msg);
    ASSERT_TRUE(btData != nullptr);
}

/**
 * @tc.name: CheckBtRecord005
 * @tc.desc: Test NdefBtDataParserTest CheckBtRecord.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, CheckBtRecord005, TestSize.Level1)
{
    std::string msg = "D220566170706C69636174696F6E2F766E642E626C7565746F6F74682E60"
                      "702E6F6F625600BE17010E7F04050949435341040D14042C0B030B110C11"
                      "0E111E11001236FF027D0320010240005A45303031810800113000190103"
                      "021901010101020306047F0E0117BE020E52726364687A5238363739393532";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->CheckBtRecord(msg);
    ASSERT_TRUE(btData != nullptr);
}

/**
 * @tc.name: CheckBtRecord006
 * @tc.desc: Test NdefBtDataParserTest CheckBtRecord.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, CheckBtRecord006, TestSize.Level1)
{
    std::string msg = "D220566170706C69636174696F6E2F766E642E626C7565746F6F74682E6C"
                      "652E6F6F625600BE17010E7F04050949435341040D14042C0B030B110C11"
                      "0E111E11001236FF027D0320010240005A45303031810800113000190103"
                      "021901010101020306047F0E0117BE020E52726364687A5238363739393532";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->CheckBtRecord(msg);
    ASSERT_TRUE(btData != nullptr);
}

/**
 * @tc.name: CheckBtRecord007
 * @tc.desc: Test NdefBtDataParserTest CheckBtRecord.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, CheckBtRecord007, TestSize.Level1)
{
    std::string msg = "D220566170706C69636174696F6E2F766E642E626C7565746F6F74682E6C"
                      "650E6F6F625600BE17010E7F04050949435341040D14042C0B030B110C11"
                      "0E111E11001236FF027D0320010240005A45303031810800113000190103"
                      "021901010101020306047F0E0117BE020E52726364687A5238363739393532";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->CheckBtRecord(msg);
    ASSERT_TRUE(btData != nullptr);
}

/**
 * @tc.name: CheckBtRecord008
 * @tc.desc: Test NdefBtDataParserTest CheckBtRecord.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, CheckBtRecord008, TestSize.Level1)
{
    std::string msg = "D220566170706C69636174696F6E2F766E642E626C7565746F6F74682E60"
                      "650E6F6F625600BE17010E7F04050949435341040D14042C0B030B110C11"
                      "0E111E11001236FF027D0320010240005A45303031810800113000190103"
                      "021901010101020306047F0E0117BE020E52726364687A5238363739393532";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->CheckBtRecord(msg);
    ASSERT_TRUE(btData != nullptr);
}

/**
 * @tc.name: CheckBtRecord009
 * @tc.desc: Test NdefBtDataParserTest CheckBtRecord.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, CheckBtRecord009, TestSize.Level1)
{
    std::string msg = "D220566170706C69636174696F6E2F766E642E626C7565746F6F74682E60"
                      "701E6F6F625600BE17010E7F04050949435341040D14042C0B030B110C11"
                      "0E111E11001236FF027D0320010240005A45303031810800113000190103"
                      "021901010101020306047F0E0117BE020E52726364687A5238363739393532";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->CheckBtRecord(msg);
    ASSERT_TRUE(btData != nullptr);
}

/**
 * @tc.name: IsVendorPayloadValid001
 * @tc.desc: Test NdefBtDataParserTest IsVendorPayloadValid.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, IsVendorPayloadValid001, TestSize.Level1)
{
    std::string msg = "1";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    bool ret = ndefBtDataParser->IsVendorPayloadValid(msg);
    ASSERT_TRUE(!ret);
}

/**
 * @tc.name: IsVendorPayloadValid002
 * @tc.desc: Test NdefBtDataParserTest IsVendorPayloadValid.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, IsVendorPayloadValid002, TestSize.Level1)
{
    std::string msg(600, '1');
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    bool ret = ndefBtDataParser->IsVendorPayloadValid(msg);
    ASSERT_TRUE(!ret);
}

/**
 * @tc.name: IsVendorPayloadValid003
 * @tc.desc: Test NdefBtDataParserTest IsVendorPayloadValid.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, IsVendorPayloadValid003, TestSize.Level1)
{
    std::string msg = "test";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    bool ret = ndefBtDataParser->IsVendorPayloadValid(msg);
    ASSERT_TRUE(ret);
}

/**
 * @tc.name: ParseBleRecord001
 * @tc.desc: Test NdefBtDataParserTest ParseBleRecord.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, ParseBleRecord001, TestSize.Level1)
{
    std::string payload = "D220566170706C69636174696F6E2F766E642E626C7565746F6F74682E65";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    ndefBtDataParser->ParseBleRecord(payload);
    ASSERT_TRUE(ndefBtDataParser != nullptr);
}

/**
 * @tc.name: ParseBtHandoverSelect001
 * @tc.desc: Test NdefBtDataParserTest ParseBtHandoverSelect.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, ParseBtHandoverSelect001, TestSize.Level1)
{
    std::string msg = "test";
    std::shared_ptr<NFC::KITS::NdefMessage> ndef = KITS::NdefMessage::GetNdefMessage(msg);
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    ndefBtDataParser->ParseBtHandoverSelect(ndef);
    ASSERT_TRUE(ndefBtDataParser != nullptr);
}

/**
 * @tc.name: FormatBtMacAddr001
 * @tc.desc: Test NdefBtDataParser FormatBtMacAddr with too short mac.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, FormatBtMacAddr001, TestSize.Level1)
{
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::string ret = ndefBtDataParser->FormatBtMacAddr("AB");
    ASSERT_TRUE(ret == "");
}

/**
 * @tc.name: RevertUuidStr001
 * @tc.desc: Test NdefBtDataParser RevertUuidStr with odd length uuid.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, RevertUuidStr001, TestSize.Level1)
{
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::string ret = ndefBtDataParser->RevertUuidStr("ABC");
    ASSERT_TRUE(ret == "");
}

/**
 * @tc.name: FormatUuidTo128Bit001
 * @tc.desc: Test NdefBtDataParser FormatUuidTo128Bit with mismatched length uuid.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, FormatUuidTo128Bit001, TestSize.Level1)
{
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    Bluetooth::UUID ret = ndefBtDataParser->FormatUuidTo128Bit("AB");
    ASSERT_TRUE(ret.ToString() == "");
}

/**
 * @tc.name: GetUuidFromPayload001
 * @tc.desc: Test NdefBtDataParser GetUuidFromPayload with unknown uuid type.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, GetUuidFromPayload001, TestSize.Level1)
{
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    uint32_t offset = 0;
    std::vector<Bluetooth::UUID> ret = ndefBtDataParser->GetUuidFromPayload("01020304", offset, 0x99, 1);
    ASSERT_TRUE(ret.empty() == true);
}

/**
 * @tc.name: ParseBtRecord001
 * @tc.desc: Test NdefBtDataParser ParseBtRecord with truncated short name.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, ParseBtRecord001, TestSize.Level1)
{
    std::string payload = "5600BE17010E7F04" + std::string("0508");
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->ParseBtRecord(payload);
    ASSERT_TRUE(btData != nullptr);
    ASSERT_TRUE(btData->isValid_ == false);
}

/**
 * @tc.name: ParseBtRecord002
 * @tc.desc: Test NdefBtDataParser ParseBtRecord with truncated long name.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, ParseBtRecord002, TestSize.Level1)
{
    std::string payload = "5600BE17010E7F04" + std::string("0509");
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->ParseBtRecord(payload);
    ASSERT_TRUE(btData != nullptr);
    ASSERT_TRUE(btData->isValid_ == false);
}

/**
 * @tc.name: ParseBtRecord003
 * @tc.desc: Test NdefBtDataParser ParseBtRecord with zero length uuid list.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, ParseBtRecord003, TestSize.Level1)
{
    std::string payload = "5600BE17010E7F04" + std::string("0003");
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->ParseBtRecord(payload);
    ASSERT_TRUE(btData != nullptr);
    ASSERT_TRUE(btData->isValid_ == false);
}

/**
 * @tc.name: ParseBtRecord004
 * @tc.desc: Test NdefBtDataParser ParseBtRecord with odd length uuid list.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, ParseBtRecord004, TestSize.Level1)
{
    std::string payload = "5600BE17010E7F04" + std::string("0403010203");
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->ParseBtRecord(payload);
    ASSERT_TRUE(btData != nullptr);
    ASSERT_TRUE(btData->isValid_ == false);
}

/**
 * @tc.name: ParseBtRecord005
 * @tc.desc: Test NdefBtDataParser ParseBtRecord with wrong class of device length.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, ParseBtRecord005, TestSize.Level1)
{
    std::string payload = "5600BE17010E7F04" + std::string("020D41");
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->ParseBtRecord(payload);
    ASSERT_TRUE(btData != nullptr);
    ASSERT_TRUE(btData->isValid_ == false);
}

/**
 * @tc.name: ParseBtRecord006
 * @tc.desc: Test NdefBtDataParser ParseBtRecord with truncated class of device.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, ParseBtRecord006, TestSize.Level1)
{
    std::string payload = "5600BE17010E7F04" + std::string("040D");
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->ParseBtRecord(payload);
    ASSERT_TRUE(btData != nullptr);
    ASSERT_TRUE(btData->isValid_ == false);
}

/**
 * @tc.name: ParseBtRecord007
 * @tc.desc: Test NdefBtDataParser ParseBtRecord with zero length vendor payload.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, ParseBtRecord007, TestSize.Level1)
{
    std::string payload = "5600BE17010E7F04" + std::string("00FF");
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->ParseBtRecord(payload);
    ASSERT_TRUE(btData != nullptr);
    ASSERT_TRUE(btData->isValid_ == false);
}

/**
 * @tc.name: ParseBtRecord008
 * @tc.desc: Test NdefBtDataParser ParseBtRecord with truncated vendor payload.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, ParseBtRecord008, TestSize.Level1)
{
    std::string payload = "5600BE17010E7F04" + std::string("05FF");
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->ParseBtRecord(payload);
    ASSERT_TRUE(btData != nullptr);
    ASSERT_TRUE(btData->isValid_ == false);
}

/**
 * @tc.name: ParseBtRecord009
 * @tc.desc: Test NdefBtDataParser ParseBtRecord parse 32 bit uuid list.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, ParseBtRecord009, TestSize.Level1)
{
    std::string payload = "5600BE17010E7F04" + std::string("050401020304");
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->ParseBtRecord(payload);
    ASSERT_TRUE(btData != nullptr);
    ASSERT_TRUE(btData->isValid_ == true);
    ASSERT_TRUE(btData->uuids_.size() == 1);
}

/**
 * @tc.name: ParseBtRecord010
 * @tc.desc: Test NdefBtDataParser ParseBtRecord parse 128 bit uuid list.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, ParseBtRecord010, TestSize.Level1)
{
    std::string payload = "5600BE17010E7F04" + std::string("11060102030405060708090A0B0C0D0E0F10");
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->ParseBtRecord(payload);
    ASSERT_TRUE(btData != nullptr);
    ASSERT_TRUE(btData->isValid_ == true);
    ASSERT_TRUE(btData->uuids_.size() == 1);
}

/**
 * @tc.name: ParseBleRecord002
 * @tc.desc: Test NdefBtDataParser ParseBleRecord with empty mac address.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, ParseBleRecord002, TestSize.Level1)
{
    std::string payload = "071B";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->ParseBleRecord(payload);
    ASSERT_TRUE(btData != nullptr);
    ASSERT_TRUE(btData->isValid_ == false);
}

/**
 * @tc.name: ParseBleRecord003
 * @tc.desc: Test NdefBtDataParser ParseBleRecord with valid mac address.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, ParseBleRecord003, TestSize.Level1)
{
    std::string payload = "071B" + std::string("010E7F040517");
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->ParseBleRecord(payload);
    ASSERT_TRUE(btData != nullptr);
    ASSERT_TRUE(btData->isValid_ == true);
}

/**
 * @tc.name: ParseBleRecord004
 * @tc.desc: Test NdefBtDataParser ParseBleRecord with central only role.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, ParseBleRecord004, TestSize.Level1)
{
    std::string payload = "021C01";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->ParseBleRecord(payload);
    ASSERT_TRUE(btData != nullptr);
    ASSERT_TRUE(btData->isValid_ == false);
}

/**
 * @tc.name: ParseBleRecord005
 * @tc.desc: Test NdefBtDataParser ParseBleRecord parse device name.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, ParseBleRecord005, TestSize.Level1)
{
    std::string payload = "020941";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->ParseBleRecord(payload);
    ASSERT_TRUE(btData != nullptr);
    ASSERT_TRUE(btData->name_ == "A");
}

/**
 * @tc.name: ParseBleRecord006
 * @tc.desc: Test NdefBtDataParser ParseBleRecord with empty name.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, ParseBleRecord006, TestSize.Level1)
{
    std::string payload = "0109";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->ParseBleRecord(payload);
    ASSERT_TRUE(btData != nullptr);
    ASSERT_TRUE(btData->isValid_ == false);
}

/**
 * @tc.name: ParseBleRecord007
 * @tc.desc: Test NdefBtDataParser ParseBleRecord with wrong security manager tk length.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, ParseBleRecord007, TestSize.Level1)
{
    std::string payload = "0110";
    std::shared_ptr<NdefBtDataParser> ndefBtDataParser = std::make_shared<NdefBtDataParser>();
    std::shared_ptr<BtData> btData = ndefBtDataParser->ParseBleRecord(payload);
    ASSERT_TRUE(btData != nullptr);
    ASSERT_TRUE(btData->isValid_ == false);
}

/**
 * @tc.name: CheckBtRecord010
 * @tc.desc: Test NdefBtDataParser CheckBtRecord with empty record payload.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, CheckBtRecord010, TestSize.Level1)
{
    std::string msg = "D220006170706C69636174696F6E2F766E642E626C7565746F6F74682E65702E6F6F62";
    std::shared_ptr<BtData> btData = NdefBtDataParser::CheckBtRecord(msg);
    ASSERT_TRUE(btData != nullptr);
    ASSERT_TRUE(btData->isValid_ == false);
}

/**
 * @tc.name: CheckBtRecord011
 * @tc.desc: Test NdefBtDataParser CheckBtRecord handover select without bt record.
 * @tc.type: FUNC
 */
HWTEST_F(NdefBtDataParserTest, CheckBtRecord011, TestSize.Level1)
{
    std::string msg = "D1020548730000000000";
    std::shared_ptr<BtData> btData = NdefBtDataParser::CheckBtRecord(msg);
    ASSERT_TRUE(btData != nullptr);
    ASSERT_TRUE(btData->isValid_ == false);
}
} // namespace TEST
} // namespace TAG
} // namespace NFC
} // namespace OHOS