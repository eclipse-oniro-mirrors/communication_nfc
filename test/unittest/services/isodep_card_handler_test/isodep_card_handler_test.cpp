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

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC::TAG;
using namespace OHOS::NFC::NCI;

class IsodepTestNciTagInterface : public NCI::INciTagInterface {
public:
    void SetTagListener(std::weak_ptr<INciTagInterface::ITagListener> listener) override
    {
        (void)listener;
    }

    std::vector<int> GetTechList(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return {};
    }

    uint32_t GetConnectedTech(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return 0;
    }

    std::vector<AppExecFwk::PacMap> GetTechExtrasData(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return {};
    }

    std::string GetTagUid(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return "";
    }

    bool Connect(uint32_t tagDiscId, uint32_t technology) override
    {
        (void)tagDiscId;
        (void)technology;
        return false;
    }

    bool Disconnect(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return false;
    }

    bool Reconnect(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return false;
    }

    int Transceive(uint32_t tagDiscId, const std::string& command, std::string& response) override
    {
        (void)tagDiscId;
        (void)command;
        response = transceiveResponse_;
        return transceiveResponse_.empty() ? 0 : 0;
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

    bool WriteNdef(uint32_t tagDiscId, const std::string& command) override
    {
        (void)tagDiscId;
        (void)command;
        return false;
    }

    bool FormatNdef(uint32_t tagDiscId, const std::string& key) override
    {
        (void)tagDiscId;
        (void)key;
        return false;
    }

    bool CanMakeReadOnly(uint32_t ndefType) override
    {
        (void)ndefType;
        return false;
    }

    bool SetNdefReadOnly(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return false;
    }

    bool DetectNdefInfo(uint32_t tagDiscId, std::vector<int>& ndefInfo) override
    {
        (void)tagDiscId;
        (void)ndefInfo;
        return false;
    }

    bool IsTagFieldOn(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return false;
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
        (void)timeout;
        (void)technology;
    }

    void ResetTimeout(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
    }

    uint32_t GetIsoDepMaxTransceiveLength() override
    {
        return 0xFEFF;
    }

    bool IsExtendedLengthApduSupported() override
    {
        return false;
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

    std::string transceiveResponse_;
};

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
 * @tc.desc: Test IsodepCardHandler InitTransportCardInfo with already initialized flag.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, InitTransportCardInfo002, TestSize.Level1)
{
    std::shared_ptr<NCI::INciTagInterface> nciTagProxy = nullptr;
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    isodepCardHandler->isInitialized_ = true;
    isodepCardHandler->InitTransportCardInfo();
    ASSERT_TRUE(isodepCardHandler->cardInfoVec_.empty() == true);
}

/**
 * @tc.name: CheckApduResponse001
 * @tc.desc: Test IsodepCardHandler CheckApduResponse with out of range card index.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, CheckApduResponse001, TestSize.Level1)
{
    std::shared_ptr<NCI::INciTagInterface> nciTagProxy = nullptr;
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    bool res = isodepCardHandler->CheckApduResponse("12349000", 0);
    ASSERT_TRUE(res == false);
}

/**
 * @tc.name: CheckApduResponse002
 * @tc.desc: Test IsodepCardHandler CheckApduResponse with too short response.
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
    ASSERT_TRUE(res == false);
}

/**
 * @tc.name: CheckApduResponse003
 * @tc.desc: Test IsodepCardHandler CheckApduResponse with empty rsp contain.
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
    ASSERT_TRUE(res == true);
}

/**
 * @tc.name: CheckApduResponse004
 * @tc.desc: Test IsodepCardHandler CheckApduResponse with non ok response.
 * @tc.type: FUNC
 */
HWTEST_F(IsodepCardHandlerTest, CheckApduResponse004, TestSize.Level1)
{
    std::shared_ptr<NCI::INciTagInterface> nciTagProxy = nullptr;
    std::shared_ptr<IsodepCardHandler> isodepCardHandler = std::make_shared<IsodepCardHandler>(nciTagProxy);
    bool res = isodepCardHandler->CheckApduResponse("12345678");
    ASSERT_TRUE(res == false);
}

/**
 * @tc.name: CheckApduResponse005
 * @tc.desc: Test IsodepCardHandler CheckApduResponse with matched rsp contain.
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
    ASSERT_TRUE(res == true);
}

/**
 * @tc.name: CheckApduResponse006
 * @tc.desc: Test IsodepCardHandler CheckApduResponse with unmatched rsp contain.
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
    ASSERT_TRUE(res == false);
}

/**
 * @tc.name: GetBalanceValue002
 * @tc.desc: Test IsodepCardHandler GetBalanceValue with non hex string.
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
 * @tc.desc: Test IsodepCardHandler GetBalanceValue parse balance bytes.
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
 * @tc.desc: Test IsodepCardHandler GetCardName with injected card info.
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
 * @tc.desc: Test IsodepCardHandler MatchCity with injected info and null proxy.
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
    ASSERT_TRUE(res == false);
    ASSERT_TRUE(rspApdu == "");
}

/**
 * @tc.name: GetBalance002
 * @tc.desc: Test IsodepCardHandler GetBalance with null proxy keeps balance.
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
 * @tc.desc: Test IsodepCardHandler IsSupportedTransportCard with empty response.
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
    ASSERT_TRUE(res == false);
    ASSERT_TRUE(cardIndex == 0);
}

/**
 * @tc.name: IsSupportedTransportCard004
 * @tc.desc: Test IsodepCardHandler IsSupportedTransportCard with matched response.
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
    ASSERT_TRUE(res == true);
    ASSERT_TRUE(cardIndex == 0);
}

/**
 * @tc.name: GetBalance003
 * @tc.desc: Test IsodepCardHandler GetBalance parse balance from response.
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