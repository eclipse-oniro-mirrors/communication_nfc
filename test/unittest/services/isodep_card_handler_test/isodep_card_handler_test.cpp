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

#include "isodep_card_handler.h"
#include "nci_native_selector.h"
#include "nfc_sdk_common.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC::TAG;
using namespace OHOS::NFC::NCI;
class IsodepCardHandlerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void IsodepCardHandlerTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase IsodepCardHandlerTest." << std::endl;
}

void IsodepCardHandlerTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase IsodepCardHandlerTest." << std::endl;
}

void IsodepCardHandlerTest::SetUp()
{
    std::cout << " SetUp IsodepCardHandlerTest." << std::endl;
}

void IsodepCardHandlerTest::TearDown()
{
    std::cout << " TearDown IsodepCardHandlerTest." << std::endl;
}

class IsodepTestNciTagInterface : public NCI::INciTagInterface {
public:
    void SetTagListener(std::weak_ptr<ITagListener> listener) override
    {
        (void)listener;
    }

    std::vector<int> GetTechList(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return std::vector<int> {static_cast<int>(KITS::TagTechnology::NFC_ISODEP_TECH)};
    }

    uint32_t GetConnectedTech(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return static_cast<uint32_t>(KITS::TagTechnology::NFC_ISODEP_TECH);
    }

    std::vector<AppExecFwk::PacMap> GetTechExtrasData(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return std::vector<AppExecFwk::PacMap> {AppExecFwk::PacMap()};
    }

    std::string GetTagUid(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return "5B7FCFA9";
    }

    bool Connect(uint32_t tagDiscId, uint32_t technology) override
    {
        (void)tagDiscId;
        (void)technology;
        return true;
    }

    bool Disconnect(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return true;
    }

    bool Reconnect(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return true;
    }

    int Transceive(uint32_t tagDiscId, const std::string &command, std::string &response) override
    {
        (void)tagDiscId;
        (void)command;
        response = transceiveResponse_;
        return 0;
    }

    std::string ReadNdef(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return "";
    }

    std::string FindNdefTech(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return "";
    }

    bool WriteNdef(uint32_t tagDiscId, const std::string &command) override
    {
        (void)tagDiscId;
        (void)command;
        return true;
    }

    bool FormatNdef(uint32_t tagDiscId, const std::string &key) override
    {
        (void)tagDiscId;
        (void)key;
        return true;
    }

    bool CanMakeReadOnly(uint32_t ndefType) override
    {
        (void)ndefType;
        return true;
    }

    bool SetNdefReadOnly(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return true;
    }

    bool DetectNdefInfo(uint32_t tagDiscId, std::vector<int> &ndefInfo) override
    {
        (void)tagDiscId;
        (void)ndefInfo;
        return true;
    }

    bool IsTagFieldOn(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return true;
    }

    void StartFieldOnChecking(uint32_t tagDiscId, uint32_t delayedMs) override
    {
        (void)tagDiscId;
        (void)delayedMs;
    }

    void StopFieldChecking() override {}

    void SetTimeout(uint32_t tagDiscId, uint32_t timeout, uint32_t technology) override
    {
        (void)tagDiscId;
        (void)timeout;
        (void)technology;
    }

    void GetTimeout(uint32_t tagDiscId, uint32_t &timeout, uint32_t technology) override
    {
        (void)tagDiscId;
        (void)technology;
        timeout = 0;
    }

    void ResetTimeout(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
    }

    uint32_t GetIsoDepMaxTransceiveLength() override
    {
        return 0;
    }

    bool IsExtendedLengthApduSupported() override
    {
        return true;
    }

    uint16_t GetTechMaskFromTechList(const std::vector<uint32_t> &discTech) override
    {
        (void)discTech;
        return 0;
    }

    bool VendorParseHarPackage(std::vector<std::string> &harPackages, const std::string &uri,
        std::string &vendorPackage) override
    {
        (void)harPackages;
        (void)uri;
        (void)vendorPackage;
        return false;
    }

    std::string GetVendorInfo(uint16_t type) override
    {
        (void)type;
        return "";
    }

#ifdef VENDOR_APPLICATIONS_ENABLED
    bool IsVendorProcess(const std::string &appBundleName) override
    {
        (void)appBundleName;
        return false;
    }
#endif

    std::string transceiveResponse_ = "";
};

/**
 * @tc.name: InitTransportCardInfo001
 * @tc.desc: Test IsodepCardHandlerTest InitTransportCardInfo.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, InitTransportCardInfo001, TestSize.Level1)
{
    std::shared_ptr<NCI::INciTagInterface> nciTagProxy = nullptr;
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    isodepCardHandler->InitTransportCardInfo();
    ASSERT_TRUE(isodepCardHandler != nullptr);
}

/**
 * @tc.name: IsSupportedTransportCard001
 * @tc.desc: Test IsodepCardHandlerTest IsSupportedTransportCard.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, IsSupportedTransportCard001, TestSize.Level1)
{
    std::shared_ptr<NCI::INciTagInterface> nciTagProxy = nullptr;
    uint32_t rfDiscId = 0;
    uint8_t cardIndex = 0;
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    bool res = isodepCardHandler->IsSupportedTransportCard(rfDiscId, cardIndex);
    ASSERT_TRUE(!res);
}

/**
 * @tc.name: IsSupportedTransportCard002
 * @tc.desc: Test IsodepCardHandlerTest IsSupportedTransportCard.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, IsSupportedTransportCard002, TestSize.Level1)
{
    std::shared_ptr<NCI::INciTagInterface> nciTagProxy = NciNativeSelector::GetInstance().GetNciTagInterface();
    uint32_t rfDiscId = 0;
    uint8_t cardIndex = 0;
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    bool res = isodepCardHandler->IsSupportedTransportCard(rfDiscId, cardIndex);
    ASSERT_TRUE(!res);
}

/**
 * @tc.name: GetBalance001
 * @tc.desc: Test IsodepCardHandlerTest GetBalance.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, GetBalance001, TestSize.Level1)
{
    std::shared_ptr<NCI::INciTagInterface> nciTagProxy = nullptr;
    uint32_t rfDiscId = 0;
    uint8_t cardIndex = 0;
    int balance = 0;
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    isodepCardHandler->GetBalance(rfDiscId, cardIndex, balance);
    ASSERT_TRUE(isodepCardHandler != nullptr);
}

/**
 * @tc.name: GetCardName001
 * @tc.desc: Test IsodepCardHandlerTest GetCardName.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, GetCardName001, TestSize.Level1)
{
    std::shared_ptr<NCI::INciTagInterface> nciTagProxy = nullptr;
    uint8_t cardIndex = 0;
    std::string cardName = "";
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    isodepCardHandler->GetCardName(cardIndex, cardName);
    ASSERT_TRUE(isodepCardHandler != nullptr);
}

/**
 * @tc.name: MatchCity
 * @tc.desc: Test IsodepCardHandlerTest MatchCity.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, MatchCity, TestSize.Level1)
{
    std::shared_ptr<NCI::INciTagInterface> nciTagProxy = nullptr;
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    std::string rspApdu = "";
    isodepCardHandler->MatchCity(0, 0, rspApdu);
    ASSERT_TRUE(isodepCardHandler != nullptr);
}

/**
 * @tc.name: GetBalanceValue
 * @tc.desc: Test IsodepCardHandlerTest GetBalanceValue.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, GetBalanceValue, TestSize.Level1)
{
    std::string balanceStr = "test";
    int balanceValue = 0;
    std::weak_ptr<INciTagInterface> nciTagProxy;
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    isodepCardHandler->GetBalanceValue(balanceStr, balanceValue);
    ASSERT_TRUE(isodepCardHandler != nullptr);
}

/**
 * @tc.name: GetCardName
 * @tc.desc: Test IsodepCardHandlerTest GetCardName.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, GetCardName, TestSize.Level1)
{
    uint8_t cardIndex = 1;
    std::string cardName = "test";
    std::weak_ptr<INciTagInterface> nciTagProxy;
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    isodepCardHandler->GetCardName(cardIndex, cardName);
    ASSERT_TRUE(isodepCardHandler != nullptr);
}

/**
 * @tc.name: InitTransportCardInfo002
 * @tc.desc: Test InitTransportCardInfo returns directly when already initialized.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, InitTransportCardInfo002, TestSize.Level1)
{
    std::shared_ptr<NCI::INciTagInterface> nciTagProxy = nullptr;
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    isodepCardHandler->isInitialized_ = true;
    isodepCardHandler->InitTransportCardInfo();
    ASSERT_TRUE(isodepCardHandler->cardInfoVec_.empty());
}

/**
 * @tc.name: CheckApduResponse001
 * @tc.desc: Test CheckApduResponse with out of range card index returns false.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, CheckApduResponse001, TestSize.Level1)
{
    std::shared_ptr<NCI::INciTagInterface> nciTagProxy = nullptr;
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    bool res = isodepCardHandler->CheckApduResponse("12349000", 0);
    ASSERT_TRUE(!res);
}

/**
 * @tc.name: CheckApduResponse002
 * @tc.desc: Test CheckApduResponse with too short response returns false.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, CheckApduResponse002, TestSize.Level1)
{
    std::shared_ptr<NCI::INciTagInterface> nciTagProxy = nullptr;
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    TransportCardInfo cardInfo;
    cardInfo.rspContain = "";
    isodepCardHandler->cardInfoVec_.push_back(cardInfo);
    bool res = isodepCardHandler->CheckApduResponse("123", 0);
    ASSERT_TRUE(!res);
}

/**
 * @tc.name: CheckApduResponse003
 * @tc.desc: Test CheckApduResponse delegates to single param check when rsp contain empty.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, CheckApduResponse003, TestSize.Level1)
{
    std::shared_ptr<NCI::INciTagInterface> nciTagProxy = nullptr;
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    TransportCardInfo cardInfo;
    cardInfo.rspContain = "";
    isodepCardHandler->cardInfoVec_.push_back(cardInfo);
    bool res = isodepCardHandler->CheckApduResponse("12349000", 0);
    ASSERT_TRUE(res);
}

/**
 * @tc.name: CheckApduResponse004
 * @tc.desc: Test single param CheckApduResponse with non ok response returns false.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, CheckApduResponse004, TestSize.Level1)
{
    std::shared_ptr<NCI::INciTagInterface> nciTagProxy = nullptr;
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    bool res = isodepCardHandler->CheckApduResponse("12345678");
    ASSERT_TRUE(!res);
}

/**
 * @tc.name: CheckApduResponse005
 * @tc.desc: Test CheckApduResponse with matched prefix and rsp contain returns true.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, CheckApduResponse005, TestSize.Level1)
{
    std::shared_ptr<NCI::INciTagInterface> nciTagProxy = nullptr;
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    TransportCardInfo cardInfo;
    cardInfo.rspContain = "abcd";
    isodepCardHandler->cardInfoVec_.push_back(cardInfo);
    bool res = isodepCardHandler->CheckApduResponse("9F0Cabcd", 0);
    ASSERT_TRUE(res);
}

/**
 * @tc.name: CheckApduResponse006
 * @tc.desc: Test CheckApduResponse with unmatched rsp contain returns false.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, CheckApduResponse006, TestSize.Level1)
{
    std::shared_ptr<NCI::INciTagInterface> nciTagProxy = nullptr;
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    TransportCardInfo cardInfo;
    cardInfo.rspContain = "abcd";
    isodepCardHandler->cardInfoVec_.push_back(cardInfo);
    bool res = isodepCardHandler->CheckApduResponse("9F0CXXXX", 0);
    ASSERT_TRUE(!res);
}

/**
 * @tc.name: GetBalanceValue002
 * @tc.desc: Test GetBalanceValue with non hex string keeps balance unchanged.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, GetBalanceValue002, TestSize.Level1)
{
    std::weak_ptr<INciTagInterface> nciTagProxy;
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    std::string balanceStr = "gggggggg";
    int balanceValue = -1;
    isodepCardHandler->GetBalanceValue(balanceStr, balanceValue);
    ASSERT_TRUE(balanceValue == -1);
}

/**
 * @tc.name: GetBalanceValue003
 * @tc.desc: Test GetBalanceValue parses balance bytes to value.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, GetBalanceValue003, TestSize.Level1)
{
    std::weak_ptr<INciTagInterface> nciTagProxy;
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    std::string balanceStr = "00000064";
    int balanceValue = -1;
    isodepCardHandler->GetBalanceValue(balanceStr, balanceValue);
    ASSERT_TRUE(balanceValue == 100);
}

/**
 * @tc.name: GetCardName002
 * @tc.desc: Test GetCardName returns card name from injected card info.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, GetCardName002, TestSize.Level1)
{
    std::shared_ptr<NCI::INciTagInterface> nciTagProxy = nullptr;
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    TransportCardInfo cardInfo;
    cardInfo.name = "CardA";
    isodepCardHandler->cardInfoVec_.push_back(cardInfo);
    std::string cardName = "";
    isodepCardHandler->GetCardName(0, cardName);
    ASSERT_TRUE(cardName == "CardA");
}

/**
 * @tc.name: MatchCity001
 * @tc.desc: Test MatchCity with injected card info but null proxy returns false.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, MatchCity001, TestSize.Level1)
{
    std::shared_ptr<NCI::INciTagInterface> nciTagProxy = nullptr;
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    TransportCardInfo cardInfo;
    cardInfo.checkApdus.push_back("00A40000");
    isodepCardHandler->cardInfoVec_.push_back(cardInfo);
    std::string rspApdu = "";
    bool res = isodepCardHandler->MatchCity(0, 0, rspApdu);
    ASSERT_TRUE(!res);
    ASSERT_TRUE(rspApdu == "");
}

/**
 * @tc.name: GetBalance002
 * @tc.desc: Test GetBalance with injected card info but null proxy keeps balance unchanged.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, GetBalance002, TestSize.Level1)
{
    std::shared_ptr<NCI::INciTagInterface> nciTagProxy = nullptr;
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    TransportCardInfo cardInfo;
    cardInfo.balanceApdus.push_back("00A40000");
    isodepCardHandler->cardInfoVec_.push_back(cardInfo);
    int balance = -1;
    isodepCardHandler->GetBalance(0, 0, balance);
    ASSERT_TRUE(balance == -1);
}

/**
 * @tc.name: IsSupportedTransportCard003
 * @tc.desc: Test IsSupportedTransportCard with empty transceive response returns false.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, IsSupportedTransportCard003, TestSize.Level1)
{
    std::shared_ptr<IsodepTestNciTagInterface> nciTagProxy = std::make_shared<IsodepTestNciTagInterface>();
    nciTagProxy->transceiveResponse_ = "";
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    TransportCardInfo cardInfo;
    cardInfo.checkApdus.push_back("00A40000");
    isodepCardHandler->cardInfoVec_.push_back(cardInfo);
    uint8_t cardIndex = 0;
    bool res = isodepCardHandler->IsSupportedTransportCard(0, cardIndex);
    ASSERT_TRUE(!res);
    ASSERT_TRUE(cardIndex == 0);
}

/**
 * @tc.name: IsSupportedTransportCard004
 * @tc.desc: Test IsSupportedTransportCard with matched response returns true.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, IsSupportedTransportCard004, TestSize.Level1)
{
    std::shared_ptr<IsodepTestNciTagInterface> nciTagProxy = std::make_shared<IsodepTestNciTagInterface>();
    nciTagProxy->transceiveResponse_ = "9F0Cabcd";
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    TransportCardInfo cardInfo;
    cardInfo.checkApdus.push_back("00A40000");
    cardInfo.rspContain = "abcd";
    isodepCardHandler->cardInfoVec_.push_back(cardInfo);
    uint8_t cardIndex = 0;
    bool res = isodepCardHandler->IsSupportedTransportCard(0, cardIndex);
    ASSERT_TRUE(res);
    ASSERT_TRUE(cardIndex == 0);
}

/**
 * @tc.name: GetBalance003
 * @tc.desc: Test GetBalance parses balance from transceive response.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, GetBalance003, TestSize.Level1)
{
    std::shared_ptr<IsodepTestNciTagInterface> nciTagProxy = std::make_shared<IsodepTestNciTagInterface>();
    nciTagProxy->transceiveResponse_ = "0000000000009000";
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    TransportCardInfo cardInfo;
    cardInfo.balanceApdus.push_back("00A40000");
    isodepCardHandler->cardInfoVec_.push_back(cardInfo);
    int balance = -1;
    isodepCardHandler->GetBalance(0, 0, balance);
    ASSERT_TRUE(balance == 0);
}

} // namespace TEST
} // namespace NFC
} // namespace OHOS