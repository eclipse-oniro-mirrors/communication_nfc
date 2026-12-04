/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "ndef_wifi_data_parser.h"

namespace OHOS {
namespace NFC {
namespace TAG {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class NdefWifiDataParserTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void NdefWifiDataParserTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NdefWifiDataParserTest." << std::endl;
}

void NdefWifiDataParserTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NdefWifiDataParserTest." << std::endl;
}

void NdefWifiDataParserTest::SetUp()
{
    std::cout << " SetUp NdefWifiDataParserTest." << std::endl;
}

void NdefWifiDataParserTest::TearDown()
{
    std::cout << " TearDown NdefWifiDataParserTest." << std::endl;
}

/**
 * @tc.name: CheckWifiRecord001
 * @tc.desc: Test NdefWifiDataParserTest CheckWifiRecord.
 * @tc.type: FUNC
 */
HWTEST_F(NdefWifiDataParserTest, CheckWifiRecord001, TestSize.Level1)
{
    std::string msg = "";
    std::shared_ptr<WifiData> wifiData = NdefWifiDataParser::CheckWifiRecord(msg);
    ASSERT_TRUE(wifiData != nullptr);
}

/**
 * @tc.name: CheckWifiRecord002
 * @tc.desc: Test NdefWifiDataParserTest CheckWifiRecord.
 * @tc.type: FUNC
 */
HWTEST_F(NdefWifiDataParserTest, CheckWifiRecord002, TestSize.Level1)
{
    std::string msg = "CheckWifiRecord";
    std::shared_ptr<WifiData> wifiData = NdefWifiDataParser::CheckWifiRecord(msg);
    ASSERT_TRUE(wifiData != nullptr);
}

/**
 * @tc.name: CheckWifiRecord003
 * @tc.desc: Test NdefWifiDataParserTest CheckWifiRecord.
 * @tc.type: FUNC
 */
HWTEST_F(NdefWifiDataParserTest, CheckWifiRecord003, TestSize.Level1)
{
    std::string msg = "DA1736016170706C69636174696F6E2F766E642E7766612E77736331100E0032"
                      "10260001011045000741646143393239100300020020100F0002000110270008"
                      "383838383838383810200006FFFFFFFFFFFF";
    std::shared_ptr<WifiData> wifiData = NdefWifiDataParser::CheckWifiRecord(msg);
    ASSERT_TRUE(wifiData != nullptr);
}

/**
 * @tc.name: GetTypeFromPayload001
 * @tc.desc: Test NdefWifiDataParser GetTypeFromPayload with empty payload.
 * @tc.type: FUNC
 */
HWTEST_F(NdefWifiDataParserTest, GetTypeFromPayload001, TestSize.Level1)
{
    std::shared_ptr<WifiData> data = std::make_shared<WifiData>();
    uint32_t offset = 0;
    uint16_t type = NdefWifiDataParser::GetTypeFromPayload("", offset, data);
    ASSERT_TRUE(type == 0);
    ASSERT_TRUE(data->isValid_ == false);
}

/**
 * @tc.name: GetValueFromPayload001
 * @tc.desc: Test NdefWifiDataParser GetValueFromPayload with too large length.
 * @tc.type: FUNC
 */
HWTEST_F(NdefWifiDataParserTest, GetValueFromPayload001, TestSize.Level1)
{
    uint32_t offset = 0;
    std::string value = NdefWifiDataParser::GetValueFromPayload("0102", offset, 2001);
    ASSERT_TRUE(value == "");
}

/**
 * @tc.name: SetKeyMgmt001
 * @tc.desc: Test NdefWifiDataParser SetKeyMgmt with open auth type.
 * @tc.type: FUNC
 */
HWTEST_F(NdefWifiDataParserTest, SetKeyMgmt001, TestSize.Level1)
{
    std::string keyMgmt = "";
    NdefWifiDataParser::SetKeyMgmt(keyMgmt, 0x0001);
    ASSERT_TRUE(keyMgmt == Wifi::KEY_MGMT_NONE);
}

/**
 * @tc.name: SetKeyMgmt002
 * @tc.desc: Test NdefWifiDataParser SetKeyMgmt with wpa eap auth type.
 * @tc.type: FUNC
 */
HWTEST_F(NdefWifiDataParserTest, SetKeyMgmt002, TestSize.Level1)
{
    std::string keyMgmt = "";
    NdefWifiDataParser::SetKeyMgmt(keyMgmt, 0x0008);
    ASSERT_TRUE(keyMgmt == Wifi::KEY_MGMT_EAP);
}

/**
 * @tc.name: SetKeyMgmt003
 * @tc.desc: Test NdefWifiDataParser SetKeyMgmt with wpa3 sae auth type.
 * @tc.type: FUNC
 */
HWTEST_F(NdefWifiDataParserTest, SetKeyMgmt003, TestSize.Level1)
{
    std::string keyMgmt = "";
    NdefWifiDataParser::SetKeyMgmt(keyMgmt, 0x0040);
    ASSERT_TRUE(keyMgmt == Wifi::KEY_MGMT_SAE);
}

/**
 * @tc.name: ParseWiFiPayload001
 * @tc.desc: Test NdefWifiDataParser ParseWiFiPayload with zero credential length.
 * @tc.type: FUNC
 */
HWTEST_F(NdefWifiDataParserTest, ParseWiFiPayload001, TestSize.Level1)
{
    std::string payload = "100E0000";
    std::shared_ptr<WifiData> wifiData = NdefWifiDataParser::ParseWiFiPayload(payload);
    ASSERT_TRUE(wifiData != nullptr);
    ASSERT_TRUE(wifiData->isValid_ == false);
}

/**
 * @tc.name: ParseWiFiPayload002
 * @tc.desc: Test NdefWifiDataParser ParseWiFiPayload with empty ssid.
 * @tc.type: FUNC
 */
HWTEST_F(NdefWifiDataParserTest, ParseWiFiPayload002, TestSize.Level1)
{
    std::string payload = "100E0004" + std::string("10450000");
    std::shared_ptr<WifiData> wifiData = NdefWifiDataParser::ParseWiFiPayload(payload);
    ASSERT_TRUE(wifiData != nullptr);
    ASSERT_TRUE(wifiData->isValid_ == false);
}

/**
 * @tc.name: ParseWiFiPayload003
 * @tc.desc: Test NdefWifiDataParser ParseWiFiPayload with too long network key.
 * @tc.type: FUNC
 */
HWTEST_F(NdefWifiDataParserTest, ParseWiFiPayload003, TestSize.Level1)
{
    std::string payload = "100E0045" + std::string("10270041") + std::string(130, '3');
    std::shared_ptr<WifiData> wifiData = NdefWifiDataParser::ParseWiFiPayload(payload);
    ASSERT_TRUE(wifiData != nullptr);
    ASSERT_TRUE(wifiData->isValid_ == false);
}

/**
 * @tc.name: ParseWiFiPayload004
 * @tc.desc: Test NdefWifiDataParser ParseWiFiPayload with empty key and wpa auth.
 * @tc.type: FUNC
 */
HWTEST_F(NdefWifiDataParserTest, ParseWiFiPayload004, TestSize.Level1)
{
    std::string payload = "100E0015" + std::string("1045000741646143393239") + std::string("10270000") +
                          std::string("100300020020");
    std::shared_ptr<WifiData> wifiData = NdefWifiDataParser::ParseWiFiPayload(payload);
    ASSERT_TRUE(wifiData != nullptr);
    ASSERT_TRUE(wifiData->isValid_ == false);
}

/**
 * @tc.name: ParseWiFiPayload005
 * @tc.desc: Test NdefWifiDataParser ParseWiFiPayload with wrong auth type length.
 * @tc.type: FUNC
 */
HWTEST_F(NdefWifiDataParserTest, ParseWiFiPayload005, TestSize.Level1)
{
    std::string payload = "100E0005" + std::string("1003000101");
    std::shared_ptr<WifiData> wifiData = NdefWifiDataParser::ParseWiFiPayload(payload);
    ASSERT_TRUE(wifiData != nullptr);
    ASSERT_TRUE(wifiData->isValid_ == false);
}

/**
 * @tc.name: ParseWiFiPayload006
 * @tc.desc: Test NdefWifiDataParser ParseWiFiPayload with zero auth type.
 * @tc.type: FUNC
 */
HWTEST_F(NdefWifiDataParserTest, ParseWiFiPayload006, TestSize.Level1)
{
    std::string payload = "100E0008" + std::string("100300020000");
    std::shared_ptr<WifiData> wifiData = NdefWifiDataParser::ParseWiFiPayload(payload);
    ASSERT_TRUE(wifiData != nullptr);
    ASSERT_TRUE(wifiData->isValid_ == false);
}

/**
 * @tc.name: ParseWiFiPayload007
 * @tc.desc: Test NdefWifiDataParser ParseWiFiPayload with empty vendor extension.
 * @tc.type: FUNC
 */
HWTEST_F(NdefWifiDataParserTest, ParseWiFiPayload007, TestSize.Level1)
{
    std::string payload = "100E0004" + std::string("10490000");
    std::shared_ptr<WifiData> wifiData = NdefWifiDataParser::ParseWiFiPayload(payload);
    ASSERT_TRUE(wifiData != nullptr);
    ASSERT_TRUE(wifiData->isValid_ == false);
}

/**
 * @tc.name: ParseWiFiPayload008
 * @tc.desc: Test NdefWifiDataParser ParseWiFiPayload save vendor extension payload.
 * @tc.type: FUNC
 */
HWTEST_F(NdefWifiDataParserTest, ParseWiFiPayload008, TestSize.Level1)
{
    std::string payload = "100E000C" + std::string("1049000412345678");
    std::shared_ptr<WifiData> wifiData = NdefWifiDataParser::ParseWiFiPayload(payload);
    ASSERT_TRUE(wifiData != nullptr);
    ASSERT_TRUE(wifiData->vendorPayload_ == "12345678");
}

/**
 * @tc.name: CheckWifiRecord004
 * @tc.desc: Test NdefWifiDataParser CheckWifiRecord with non wifi record type.
 * @tc.type: FUNC
 */
HWTEST_F(NdefWifiDataParserTest, CheckWifiRecord004, TestSize.Level1)
{
    std::string msg = "D10404" + std::string("31323334") + std::string("3132");
    std::shared_ptr<WifiData> wifiData = NdefWifiDataParser::CheckWifiRecord(msg);
    ASSERT_TRUE(wifiData != nullptr);
    ASSERT_TRUE(wifiData->isValid_ == false);
}

/**
 * @tc.name: CheckWifiRecord005
 * @tc.desc: Test NdefWifiDataParser CheckWifiRecord with too many records.
 * @tc.type: FUNC
 */
HWTEST_F(NdefWifiDataParserTest, CheckWifiRecord005, TestSize.Level1)
{
    std::string msg = "D00000";
    for (int i = 0; i < 1999; i++) {
        msg += "500000";
    }
    msg += "900000";
    std::shared_ptr<WifiData> wifiData = NdefWifiDataParser::CheckWifiRecord(msg);
    ASSERT_TRUE(wifiData != nullptr);
    ASSERT_TRUE(wifiData->isValid_ == false);
}
} // namespace TEST
} // namespace TAG
} // namespace NFC
} // namespace OHOS