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
#define private public
#define protected public

#include <gtest/gtest.h>
#include <string>
#include <vector>

#include "nfa_api.h"
#include "nfc_brcm_defs.h"
#include "tag_nci_adapter_common.h"
#include "tag_nci_adapter_rw.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
const uint8_t NDEF_FLAG_SUPPORTED = 0x02;
const uint8_t NDEF_FLAG_UNKNOWN = 0x04;
const uint8_t NDEF_FLAG_READ_ONLY = 0x10;
const uint32_t NDEF_MODE_RO = 1;
const uint32_t NDEF_MODE_RW = 2;
const uint32_t CUSTOM_TIMEOUT = 777;

class TagNciAdapterRwTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void TagNciAdapterRwTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase TagNciAdapterRwTest." << std::endl;
}

void TagNciAdapterRwTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase TagNciAdapterRwTest." << std::endl;
}

void TagNciAdapterRwTest::SetUp()
{
    std::cout << " SetUp TagNciAdapterRwTest." << std::endl;
}

void TagNciAdapterRwTest::TearDown()
{
    std::cout << " TearDown TagNciAdapterRwTest." << std::endl;
}

/**
 * @tc.name: GetInstance001
 * @tc.desc: Test TagNciAdapterRw GetInstance return same singleton.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, GetInstance001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    NCI::TagNciAdapterRw &instance2 = NCI::TagNciAdapterRw::GetInstance();
    ASSERT_TRUE(&instance == &instance2);
}

/**
 * @tc.name: SetGetTimeout001
 * @tc.desc: Test TagNciAdapterRw SetTimeout GetTimeout with valid and invalid technology.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, SetGetTimeout001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    common.ResetTimeout();
    uint32_t defaultTimeout = instance.GetTimeout(0);
    uint32_t invalidTimeout = instance.GetTimeout(0xFF);
    ASSERT_TRUE(defaultTimeout == invalidTimeout);
    instance.SetTimeout(CUSTOM_TIMEOUT, NCI::TagNciAdapterCommon::TARGET_TYPE_ISO14443_3A);
    uint32_t customTimeout = instance.GetTimeout(NCI::TagNciAdapterCommon::TARGET_TYPE_ISO14443_3A);
    ASSERT_TRUE(customTimeout == CUSTOM_TIMEOUT);
    instance.SetTimeout(CUSTOM_TIMEOUT, 0);
    uint32_t keptTimeout = instance.GetTimeout(0);
    ASSERT_TRUE(keptTimeout == defaultTimeout);
    common.ResetTimeout();
}

/**
 * @tc.name: HandleFieldCheckResult001
 * @tc.desc: Test TagNciAdapterRw HandleFieldCheckResult update field on flag.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, HandleFieldCheckResult001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    instance.HandleFieldCheckResult(NFA_STATUS_OK);
    ASSERT_TRUE(instance.isTagFieldOn_ == true);
    instance.HandleFieldCheckResult(NFA_STATUS_FAILED);
    ASSERT_TRUE(instance.isTagFieldOn_ == false);
}

/**
 * @tc.name: ResetTagFieldOnFlag001
 * @tc.desc: Test TagNciAdapterRw ResetTagFieldOnFlag set field on flag.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, ResetTagFieldOnFlag001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    instance.isTagFieldOn_ = false;
    instance.ResetTagFieldOnFlag();
    ASSERT_TRUE(instance.isTagFieldOn_ == true);
}

/**
 * @tc.name: HandleNdefCheckResultOk001
 * @tc.desc: Test TagNciAdapterRw HandleNdefCheckResult with status ok.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, HandleNdefCheckResultOk001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    instance.HandleNdefCheckResult(static_cast<uint8_t>(NFA_STATUS_OK), 10, NDEF_FLAG_READ_ONLY, 20);
    ASSERT_TRUE(instance.lastNdefCheckedStatus_ == NFA_STATUS_OK);
    ASSERT_TRUE(instance.isNdefCapable_ == true);
    ASSERT_TRUE(instance.lastCheckedNdefSize_ == 10);
    ASSERT_TRUE(instance.lastCheckedNdefMaxSize_ == 20);
    ASSERT_TRUE(instance.lastCheckedNdefMode_ == NDEF_MODE_RO);
    instance.HandleNdefCheckResult(static_cast<uint8_t>(NFA_STATUS_OK), 5, 0, 6);
    ASSERT_TRUE(instance.lastCheckedNdefMode_ == NDEF_MODE_RW);
}

/**
 * @tc.name: HandleNdefCheckResultFail001
 * @tc.desc: Test TagNciAdapterRw HandleNdefCheckResult with status failed.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, HandleNdefCheckResultFail001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    instance.HandleNdefCheckResult(static_cast<uint8_t>(NFA_STATUS_FAILED), 0, NDEF_FLAG_SUPPORTED, 0);
    ASSERT_TRUE(instance.lastNdefCheckedStatus_ == NFA_STATUS_FAILED);
    ASSERT_TRUE(instance.isNdefCapable_ == true);
    ASSERT_TRUE(instance.lastCheckedNdefSize_ == 0);
    instance.HandleNdefCheckResult(static_cast<uint8_t>(NFA_STATUS_FAILED), 0,
        NDEF_FLAG_SUPPORTED | NDEF_FLAG_UNKNOWN, 0);
    ASSERT_TRUE(instance.isNdefCapable_ == false);
}

/**
 * @tc.name: HandleNdefCheckResultTimeout001
 * @tc.desc: Test TagNciAdapterRw HandleNdefCheckResult with status timeout.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, HandleNdefCheckResultTimeout001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    instance.HandleNdefCheckResult(static_cast<uint8_t>(NFA_STATUS_TIMEOUT), 5, 0, 5);
    ASSERT_TRUE(instance.isNdefCapable_ == false);
    ASSERT_TRUE(instance.lastCheckedNdefSize_ == 0);
    ASSERT_TRUE(instance.lastCheckedNdefMaxSize_ == 0);
}

/**
 * @tc.name: TagStateTransitions001
 * @tc.desc: Test TagNciAdapterRw tag state transitions.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, TagStateTransitions001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    instance.SetTagActivated();
    ASSERT_TRUE(instance.GetTagState() == NCI::TagNciAdapterRw::ACTIVE);
    instance.SetTagDeactivated(true);
    ASSERT_TRUE(instance.GetTagState() == NCI::TagNciAdapterRw::SLEEP);
    instance.SetTagDeactivated(false);
    ASSERT_TRUE(instance.GetTagState() == NCI::TagNciAdapterRw::IDLE);
}

/**
 * @tc.name: IsTagDeactivating001
 * @tc.desc: Test TagNciAdapterRw IsTagDeactivating reflect waiting flag.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, IsTagDeactivating001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    instance.isWaitingDeactRst_ = false;
    ASSERT_TRUE(instance.IsTagDeactivating() == false);
    instance.isWaitingDeactRst_ = true;
    ASSERT_TRUE(instance.IsTagDeactivating() == true);
    instance.isWaitingDeactRst_ = false;
}

/**
 * @tc.name: DisconnectInactive001
 * @tc.desc: Test TagNciAdapterRw Disconnect with inactive tag.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, DisconnectInactive001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    instance.SetTagDeactivated(false);
    ASSERT_TRUE(instance.Disconnect() == true);
}

/**
 * @tc.name: ReconnectInactive001
 * @tc.desc: Test TagNciAdapterRw Reconnect with inactive tag.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, ReconnectInactive001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    instance.SetTagDeactivated(false);
    ASSERT_TRUE(instance.Reconnect() == false);
}

/**
 * @tc.name: IsTagFieldOnInactive001
 * @tc.desc: Test TagNciAdapterRw IsTagFieldOn with inactive tag.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, IsTagFieldOnInactive001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    instance.SetTagDeactivated(false);
    ASSERT_TRUE(instance.IsTagFieldOn() == false);
}

/**
 * @tc.name: IsTagActiveWhileNfcInactive001
 * @tc.desc: Test TagNciAdapterRw IsTagActive while nfc not active.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, IsTagActiveWhileNfcInactive001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    instance.SetTagActivated();
    ASSERT_TRUE(instance.IsTagActive() == false);
    instance.SetTagDeactivated(false);
}

/**
 * @tc.name: TransceiveInactive001
 * @tc.desc: Test TagNciAdapterRw Transceive with inactive tag.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, TransceiveInactive001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    instance.SetTagDeactivated(false);
    std::string request = "00A4";
    std::string response = "";
    int ret = instance.Transceive(request, response);
    ASSERT_TRUE(ret == NFA_STATUS_BUSY);
}

/**
 * @tc.name: ReadNdefInactive001
 * @tc.desc: Test TagNciAdapterRw ReadNdef with inactive tag keeps response.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, ReadNdefInactive001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    instance.SetTagDeactivated(false);
    std::string response = "keep";
    instance.ReadNdef(response);
    ASSERT_TRUE(response == "keep");
}

/**
 * @tc.name: WriteNdefInactive001
 * @tc.desc: Test TagNciAdapterRw WriteNdef with inactive tag.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, WriteNdefInactive001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    instance.SetTagDeactivated(false);
    std::string ndefMessage = "0000";
    ASSERT_TRUE(instance.WriteNdef(ndefMessage) == false);
}

/**
 * @tc.name: FormatNdefInactive001
 * @tc.desc: Test TagNciAdapterRw FormatNdef with inactive tag.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, FormatNdefInactive001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    instance.SetTagDeactivated(false);
    ASSERT_TRUE(instance.FormatNdef() == false);
}

/**
 * @tc.name: DetectNdefInfoInactive001
 * @tc.desc: Test TagNciAdapterRw DetectNdefInfo with inactive tag.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, DetectNdefInfoInactive001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    instance.SetTagDeactivated(false);
    std::vector<int> ndefInfo;
    ASSERT_TRUE(instance.DetectNdefInfo(ndefInfo) == false);
    ASSERT_TRUE(ndefInfo.empty() == true);
}

/**
 * @tc.name: ConnectInvalid001
 * @tc.desc: Test TagNciAdapterRw Connect with out of range and inactive tag.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, ConnectInvalid001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    NCI::TagNciAdapterRw::TagState savedState = instance.tagState_;
    ASSERT_TRUE(instance.Connect(1000) == NFA_STATUS_FAILED);
    instance.SetTagActivated();
    ASSERT_TRUE(instance.Connect(0) == NFA_STATUS_FAILED);
    instance.tagState_ = savedState;
}

/**
 * @tc.name: HandleTranceiveData001
 * @tc.desc: Test TagNciAdapterRw HandleTranceiveData accumulate data in transceive.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, HandleTranceiveData001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    common.connectedProtocol_ = NCI_PROTOCOL_UNKNOWN;
    common.isLegacyMifareReader_ = false;
    uint8_t data[2] = {0x01, 0x02};
    instance.receivedData_.clear();
    instance.isInTransceive_ = false;
    instance.HandleTranceiveData(NFA_STATUS_OK, data, sizeof(data));
    ASSERT_TRUE(instance.receivedData_.empty() == true);
    instance.isInTransceive_ = true;
    instance.HandleTranceiveData(NFA_STATUS_OK, data, sizeof(data));
    ASSERT_TRUE(instance.receivedData_.size() == sizeof(data));
    instance.receivedData_.clear();
    instance.HandleTranceiveData(NFA_STATUS_CONTINUE, data, sizeof(data));
    ASSERT_TRUE(instance.receivedData_.size() == sizeof(data));
    instance.receivedData_.clear();
    instance.HandleTranceiveData(NFA_STATUS_FAILED, data, sizeof(data));
    ASSERT_TRUE(instance.receivedData_.empty() == true);
    instance.isInTransceive_ = false;
}

/**
 * @tc.name: IsT2TNackRsp001
 * @tc.desc: Test TagNciAdapterRw IsT2TNackRsp with ack nack and multi bytes.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, IsT2TNackRsp001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    uint8_t ack = 0x0A;
    ASSERT_TRUE(instance.IsT2TNackRsp(&ack, 1) == false);
    uint8_t nack = 0x00;
    ASSERT_TRUE(instance.IsT2TNackRsp(&nack, 1) == true);
    uint8_t multi[2] = {0x00, 0x00};
    ASSERT_TRUE(instance.IsT2TNackRsp(multi, 2) == false);
}

/**
 * @tc.name: HandleDeactivatedResult001
 * @tc.desc: Test TagNciAdapterRw HandleDeactivatedResult reset tag data.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, HandleDeactivatedResult001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    common.tagTechList_.push_back(1);
    instance.HandleDeactivatedResult(NFA_DEACTIVATE_TYPE_DISCOVERY);
    ASSERT_TRUE(common.tagTechList_.empty() == true);
    ASSERT_TRUE(common.connectedProtocol_ == NFC_PROTOCOL_UNKNOWN);
}

/**
 * @tc.name: IsMultiMFCTag001
 * @tc.desc: Test TagNciAdapterRw IsMultiMFCTag with multi tag and mifare protocol.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, IsMultiMFCTag001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    common.isMultiTag_ = true;
    common.connectedProtocol_ = NFC_PROTOCOL_MIFARE;
    ASSERT_TRUE(instance.IsMultiMFCTag() == true);
    common.connectedProtocol_ = NCI_PROTOCOL_UNKNOWN;
    ASSERT_TRUE(instance.IsMultiMFCTag() == false);
    common.isMultiTag_ = false;
}

/**
 * @tc.name: AbortWait001
 * @tc.desc: Test TagNciAdapterRw AbortWait keep tag state and clear protocol.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, AbortWait001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    instance.SetTagActivated();
    instance.AbortWait();
    ASSERT_TRUE(instance.GetTagState() == NCI::TagNciAdapterRw::ACTIVE);
    ASSERT_TRUE(common.connectedProtocol_ == NFC_PROTOCOL_UNKNOWN);
    instance.SetTagDeactivated(false);
}

/**
 * @tc.name: IsCashbeeCard001
 * @tc.desc: Test TagNciAdapterRw IsCashbeeCard with idle iso-dep type a state.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, IsCashbeeCard001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    NCI::TagNciAdapterRw::TagState savedState = instance.tagState_;
    uint32_t savedProtocol = common.connectedProtocol_;
    uint32_t savedType = common.connectedType_;
    instance.tagState_ = NCI::TagNciAdapterRw::IDLE;
    common.connectedProtocol_ = NFC_PROTOCOL_ISO_DEP;
    common.connectedType_ = NFC_DISCOVERY_TYPE_POLL_A;
    ASSERT_TRUE(instance.IsCashbeeCard() == true);
    common.connectedType_ = NFC_DISCOVERY_TYPE_POLL_B;
    ASSERT_TRUE(instance.IsCashbeeCard() == false);
    common.connectedType_ = NFC_DISCOVERY_TYPE_POLL_A;
    common.connectedProtocol_ = NFA_PROTOCOL_T2T;
    ASSERT_TRUE(instance.IsCashbeeCard() == false);
    common.connectedProtocol_ = NFC_PROTOCOL_ISO_DEP;
    instance.tagState_ = NCI::TagNciAdapterRw::SLEEP;
    ASSERT_TRUE(instance.IsCashbeeCard() == false);
    instance.tagState_ = savedState;
    common.connectedProtocol_ = savedProtocol;
    common.connectedType_ = savedType;
}

/**
 * @tc.name: IsMifareConnected001
 * @tc.desc: Test TagNciAdapterRw IsMifareConnected with mifare protocol.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, IsMifareConnected001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    uint32_t savedProtocol = common.connectedProtocol_;
    common.connectedProtocol_ = NFC_PROTOCOL_MIFARE;
    ASSERT_TRUE(instance.IsMifareConnected() == true);
    common.connectedProtocol_ = NCI_PROTOCOL_UNKNOWN;
    ASSERT_TRUE(instance.IsMifareConnected() == false);
    common.connectedProtocol_ = savedProtocol;
}

/**
 * @tc.name: IsNdefFormattable001
 * @tc.desc: Test TagNciAdapterRw IsNdefFormattable with each protocol branch.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, IsNdefFormattable001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    uint32_t savedProtocol = common.connectedProtocol_;
    bool savedUl = common.isMifareUltralight_;
    bool savedFelica = common.isFelicaLite_;
    bool savedDesfire = common.isMifareDESFire_;
    common.connectedProtocol_ = NFA_PROTOCOL_T1T;
    ASSERT_TRUE(instance.IsNdefFormattable() == true);
    common.connectedProtocol_ = NFA_PROTOCOL_T5T;
    ASSERT_TRUE(instance.IsNdefFormattable() == true);
    common.connectedProtocol_ = NFC_PROTOCOL_MIFARE;
    ASSERT_TRUE(instance.IsNdefFormattable() == true);
    common.connectedProtocol_ = NFA_PROTOCOL_T2T;
    common.isMifareUltralight_ = true;
    ASSERT_TRUE(instance.IsNdefFormattable() == true);
    common.isMifareUltralight_ = false;
    ASSERT_TRUE(instance.IsNdefFormattable() == false);
    common.connectedProtocol_ = NFA_PROTOCOL_T3T;
    common.isFelicaLite_ = true;
    ASSERT_TRUE(instance.IsNdefFormattable() == true);
    common.isFelicaLite_ = false;
    ASSERT_TRUE(instance.IsNdefFormattable() == false);
    common.connectedProtocol_ = NFA_PROTOCOL_ISO_DEP;
    common.isMifareDESFire_ = true;
    instance.SetTagDeactivated(false);
    ASSERT_TRUE(instance.IsNdefFormattable() == false);
    common.isMifareDESFire_ = false;
    ASSERT_TRUE(instance.IsNdefFormattable() == false);
    common.connectedProtocol_ = NCI_PROTOCOL_UNKNOWN;
    ASSERT_TRUE(instance.IsNdefFormattable() == false);
    common.connectedProtocol_ = savedProtocol;
    common.isMifareUltralight_ = savedUl;
    common.isFelicaLite_ = savedFelica;
    common.isMifareDESFire_ = savedDesfire;
}

/**
 * @tc.name: IsNdefFormatable001
 * @tc.desc: Test TagNciAdapterRw IsNdefFormatable reflect format success flag.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, IsNdefFormatable001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    bool saved = common.isNdefFormatSuccess_;
    common.isNdefFormatSuccess_ = true;
    ASSERT_TRUE(instance.IsNdefFormatable() == true);
    common.isNdefFormatSuccess_ = false;
    ASSERT_TRUE(instance.IsNdefFormatable() == false);
    common.isNdefFormatSuccess_ = saved;
}

/**
 * @tc.name: RfDiscLock001
 * @tc.desc: Test TagNciAdapterRw OnRfDiscLock and OffRfDiscLock toggle mutex.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, RfDiscLock001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    instance.OnRfDiscLock();
    ASSERT_TRUE(instance.rfDiscoveryMutex_.try_lock() == false);
    instance.OffRfDiscLock();
    ASSERT_TRUE(instance.rfDiscoveryMutex_.try_lock() == true);
    instance.rfDiscoveryMutex_.unlock();
}

/**
 * @tc.name: HandleMfcTransceiveData001
 * @tc.desc: Test TagNciAdapterRw HandleMfcTransceiveData with legacy and non legacy reader.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, HandleMfcTransceiveData001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    bool savedLegacy = common.isLegacyMifareReader_;
    bool savedRspErr = instance.isMfcTransRspErr_;
    NCI::TagNciAdapterRw::TagState savedState = instance.tagState_;
    instance.tagState_ = NCI::TagNciAdapterRw::IDLE;
    common.isLegacyMifareReader_ = false;
    std::string response = "zz";
    instance.receivedData_.clear();
    instance.receivedData_.push_back(0x01);
    ASSERT_TRUE(instance.HandleMfcTransceiveData(response) == NFA_STATUS_FAILED);
    instance.receivedData_.clear();
    ASSERT_TRUE(instance.HandleMfcTransceiveData(response) == NFA_STATUS_OK);
    ASSERT_TRUE(response == "zz");
    common.isLegacyMifareReader_ = true;
    instance.isMfcTransRspErr_ = false;
    instance.receivedData_.clear();
    instance.receivedData_.push_back(0xAB);
    response = "";
    ASSERT_TRUE(instance.HandleMfcTransceiveData(response) == NFA_STATUS_OK);
    ASSERT_TRUE(response == "AB");
    instance.isMfcTransRspErr_ = true;
    instance.receivedData_.clear();
    instance.receivedData_.push_back(0x01);
    response = "";
    ASSERT_TRUE(instance.HandleMfcTransceiveData(response) == NFA_STATUS_OK);
    ASSERT_TRUE(response == "");
    common.isLegacyMifareReader_ = savedLegacy;
    instance.isMfcTransRspErr_ = savedRspErr;
    instance.tagState_ = savedState;
}

/**
 * @tc.name: SendRawFrameForHaltPICC001
 * @tc.desc: Test TagNciAdapterRw SendRawFrameForHaltPICC without halt target.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, SendRawFrameForHaltPICC001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    uint32_t savedIface = common.connectedRfIface_;
    uint32_t savedProtocol = common.connectedProtocol_;
    common.connectedRfIface_ = NFA_INTERFACE_ISO_DEP;
    ASSERT_TRUE(instance.SendRawFrameForHaltPICC() == NFA_STATUS_OK);
    common.connectedRfIface_ = NFA_INTERFACE_FRAME;
    common.connectedProtocol_ = NCI_PROTOCOL_UNKNOWN;
    ASSERT_TRUE(instance.SendRawFrameForHaltPICC() == NFA_STATUS_OK);
    common.connectedRfIface_ = savedIface;
    common.connectedProtocol_ = savedProtocol;
}

/**
 * @tc.name: ReselectShortCircuit001
 * @tc.desc: Test TagNciAdapterRw Reselect with short circuit and timeout paths.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, ReselectShortCircuit001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    uint32_t savedIface = common.connectedRfIface_;
    bool savedTimeout = common.isNdefReadTimeOut_;
    NCI::TagNciAdapterRw::TagState savedState = instance.tagState_;
    bool savedCashbee = instance.isCashbee_;
    instance.isCashbee_ = false;
    common.connectedRfIface_ = NFA_INTERFACE_FRAME;
    ASSERT_TRUE(instance.Reselect(NFA_INTERFACE_FRAME, true) == true);
    common.isNdefReadTimeOut_ = true;
    common.connectedRfIface_ = NFA_INTERFACE_ISO_DEP;
    ASSERT_TRUE(instance.Reselect(NFA_INTERFACE_ISO_DEP, false) == false);
    ASSERT_TRUE(instance.GetTagState() == NCI::TagNciAdapterRw::INACTIVE);
    common.isNdefReadTimeOut_ = false;
    instance.tagState_ = NCI::TagNciAdapterRw::IDLE;
    ASSERT_TRUE(instance.Reselect(NFA_INTERFACE_ISO_DEP, false) == false);
    common.connectedRfIface_ = savedIface;
    common.isNdefReadTimeOut_ = savedTimeout;
    instance.tagState_ = savedState;
    instance.isCashbee_ = savedCashbee;
}

/**
 * @tc.name: DeactiveForReselect001
 * @tc.desc: Test TagNciAdapterRw DeactiveForReselect without nfa stack.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, DeactiveForReselect001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    bool savedCashbee = instance.isCashbee_;
    bool savedWaiting = instance.isWaitingDeactRst_;
    instance.isCashbee_ = false;
    ASSERT_TRUE(instance.DeactiveForReselect() == false);
    instance.isCashbee_ = true;
    ASSERT_TRUE(instance.DeactiveForReselect() == false);
    instance.isCashbee_ = savedCashbee;
    instance.isWaitingDeactRst_ = savedWaiting;
}

/**
 * @tc.name: SelectCard001
 * @tc.desc: Test TagNciAdapterRw SelectCard without nfa stack.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, SelectCard001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    bool savedCashbee = instance.isCashbee_;
    bool savedDhReq = common.isIsoDepDhReqFailed_;
    bool savedReconnecting = common.isReconnecting_;
    bool savedSwitching = common.isSwitchingRfIface_;
    uint32_t savedIdx = common.connectedTechIdx_;
    std::vector<uint32_t> savedDiscId = common.tagRfDiscIdList_;
    std::vector<uint32_t> savedProtocols = common.tagRfProtocols_;
    common.tagRfDiscIdList_ = {0};
    common.tagRfProtocols_ = {0};
    common.connectedTechIdx_ = 0;
    instance.isCashbee_ = false;
    ASSERT_TRUE(instance.SelectCard(NFA_INTERFACE_ISO_DEP) == NFA_STATUS_FAILED);
    instance.isCashbee_ = true;
    common.isIsoDepDhReqFailed_ = false;
    ASSERT_TRUE(instance.SelectCard(NFA_INTERFACE_ISO_DEP) == NFA_STATUS_FAILED);
    instance.isCashbee_ = savedCashbee;
    common.isIsoDepDhReqFailed_ = savedDhReq;
    common.isReconnecting_ = savedReconnecting;
    common.isSwitchingRfIface_ = savedSwitching;
    common.connectedTechIdx_ = savedIdx;
    common.tagRfDiscIdList_ = savedDiscId;
    common.tagRfProtocols_ = savedProtocols;
}

/**
 * @tc.name: RetryToWaitSuccess001
 * @tc.desc: Test TagNciAdapterRw RetryToWaitSuccess with multi mfc and reconnected states.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, RetryToWaitSuccess001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    bool savedMultiTag = common.isMultiTag_;
    bool savedMultiSupported = common.isMultiTagSupported_;
    bool savedMultiProto = common.isMultiProtoMFC_;
    bool savedReconnected = common.isReconnected_;
    bool savedReconnecting = common.isReconnecting_;
    bool savedCashbee = instance.isCashbee_;
    uint32_t savedDiscRst = common.discRstEvtNum_;
    uint32_t savedProtocol = common.connectedProtocol_;
    NCI::TagNciAdapterRw::TagState savedState = instance.tagState_;
    common.isMultiTag_ = true;
    common.isMultiTagSupported_ = true;
    common.connectedProtocol_ = NFC_PROTOCOL_MIFARE;
    common.isMultiProtoMFC_ = false;
    common.isReconnected_ = false;
    common.isReconnecting_ = false;
    common.discRstEvtNum_ = 5;
    instance.tagState_ = NCI::TagNciAdapterRw::IDLE;
    ASSERT_TRUE(instance.RetryToWaitSuccess(NFA_INTERFACE_ISO_DEP) == NFA_STATUS_FAILED);
    ASSERT_TRUE(common.isMultiProtoMFC_ == true);
    ASSERT_TRUE(common.discRstEvtNum_ == 0);
    common.isReconnected_ = true;
    common.isReconnecting_ = false;
    instance.tagState_ = NCI::TagNciAdapterRw::ACTIVE;
    instance.isCashbee_ = false;
    ASSERT_TRUE(instance.RetryToWaitSuccess(NFA_INTERFACE_ISO_DEP) == NFA_STATUS_OK);
    common.isMultiTag_ = savedMultiTag;
    common.isMultiTagSupported_ = savedMultiSupported;
    common.isMultiProtoMFC_ = savedMultiProto;
    common.isReconnected_ = savedReconnected;
    common.isReconnecting_ = savedReconnecting;
    common.discRstEvtNum_ = savedDiscRst;
    common.connectedProtocol_ = savedProtocol;
    instance.isCashbee_ = savedCashbee;
    instance.tagState_ = savedState;
}

/**
 * @tc.name: RetryThreeTimes001
 * @tc.desc: Test TagNciAdapterRw RetryThreeTimes stop after reconnected.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, RetryThreeTimes001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    bool savedReconnected = common.isReconnected_;
    common.isReconnected_ = true;
    instance.RetryThreeTimes(0);
    ASSERT_TRUE(common.isReconnected_ == true);
    common.isReconnected_ = savedReconnected;
}

/**
 * @tc.name: SetReadOnly001
 * @tc.desc: Test TagNciAdapterRw SetReadOnly without nfa stack.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, SetReadOnly001, TestSize.Level1)
{
    NCI::TagNciAdapterRw &instance = NCI::TagNciAdapterRw::GetInstance();
    ASSERT_TRUE(instance.SetReadOnly() == false);
}
}
}
}
