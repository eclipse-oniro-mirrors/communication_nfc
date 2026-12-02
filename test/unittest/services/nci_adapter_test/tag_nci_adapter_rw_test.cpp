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
#include <mutex>
#include <string>
#include <vector>

#include "ndef_utils.h"
#include "nfa_api.h"
#include "nfa_rw_api.h"
#include "nfc_api.h"
#include "nfc_hal_api.h"
#include "nfc_config.h"
#include "nfc_sdk_common.h"
#include "synchronize_event.h"
#include "tag_nci_adapter_common.h"
#define private public
#include "tag_nci_adapter_rw.h"
#undef private

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC::NCI;

namespace {
constexpr uint8_t NDEF_FL_SUPPORTED = 0x02;
constexpr uint8_t NDEF_FL_UNKNOWN = 0x04;
constexpr uint8_t NDEF_FL_READ_ONLY = 0x10;
constexpr uint32_t NDEF_MODE_RO = 1;
constexpr uint32_t NDEF_MODE_RW = 2;
constexpr uint32_t CUSTOM_TIMEOUT = 777;
} // namespace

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
 * @tc.name: SetGetTimeout001
 * @tc.desc: Test TagNciAdapterRw SetTimeout/GetTimeout for valid and invalid technologies.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, SetGetTimeout001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();
    common.ResetTimeout();

    uint32_t defaultTimeout = rw.GetTimeout(0);
    ASSERT_TRUE(defaultTimeout == rw.GetTimeout(0xFF));

    rw.SetTimeout(CUSTOM_TIMEOUT, TagNciAdapterCommon::TARGET_TYPE_ISO14443_3A);
    ASSERT_TRUE(rw.GetTimeout(TagNciAdapterCommon::TARGET_TYPE_ISO14443_3A) == CUSTOM_TIMEOUT);

    rw.SetTimeout(CUSTOM_TIMEOUT, 0);
    ASSERT_TRUE(rw.GetTimeout(0) == defaultTimeout);

    common.ResetTimeout();
}

/**
 * @tc.name: HandleFieldCheckResult001
 * @tc.desc: Test TagNciAdapterRw HandleFieldCheckResult updates the field-on flag.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, HandleFieldCheckResult001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    rw.HandleFieldCheckResult(NFA_STATUS_OK);
    ASSERT_TRUE(rw.isTagFieldOn_);
    rw.HandleFieldCheckResult(NFA_STATUS_FAILED);
    ASSERT_FALSE(rw.isTagFieldOn_);
}

/**
 * @tc.name: HandleNdefCheckResultOk001
 * @tc.desc: Test TagNciAdapterRw HandleNdefCheckResult on a successful read-only check.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, HandleNdefCheckResultOk001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    rw.HandleNdefCheckResult(static_cast<uint8_t>(NFA_STATUS_OK), 10, NDEF_FL_READ_ONLY, 20);
    ASSERT_TRUE(rw.lastNdefCheckedStatus_ == NFA_STATUS_OK);
    ASSERT_TRUE(rw.isNdefCapable_);
    ASSERT_TRUE(rw.lastCheckedNdefSize_ == 10);
    ASSERT_TRUE(rw.lastCheckedNdefMaxSize_ == 20);
    ASSERT_TRUE(rw.lastCheckedNdefMode_ == NDEF_MODE_RO);

    rw.HandleNdefCheckResult(static_cast<uint8_t>(NFA_STATUS_OK), 5, 0, 6);
    ASSERT_TRUE(rw.lastCheckedNdefMode_ == NDEF_MODE_RW);
}

/**
 * @tc.name: HandleNdefCheckResultFail001
 * @tc.desc: Test TagNciAdapterRw HandleNdefCheckResult for supported and unsupported failures.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, HandleNdefCheckResultFail001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    rw.HandleNdefCheckResult(static_cast<uint8_t>(NFA_STATUS_FAILED), 0, NDEF_FL_SUPPORTED, 0);
    ASSERT_TRUE(rw.lastNdefCheckedStatus_ == NFA_STATUS_FAILED);
    ASSERT_TRUE(rw.isNdefCapable_);
    ASSERT_TRUE(rw.lastCheckedNdefSize_ == 0);

    rw.HandleNdefCheckResult(static_cast<uint8_t>(NFA_STATUS_FAILED), 0,
        NDEF_FL_SUPPORTED | NDEF_FL_UNKNOWN, 0);
    ASSERT_FALSE(rw.isNdefCapable_);
}

/**
 * @tc.name: HandleNdefCheckResultTimeout001
 * @tc.desc: Test TagNciAdapterRw HandleNdefCheckResult timeout branch clears sizes.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, HandleNdefCheckResultTimeout001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    rw.HandleNdefCheckResult(static_cast<uint8_t>(NFA_STATUS_TIMEOUT), 5, 0, 5);
    ASSERT_FALSE(rw.isNdefCapable_);
    ASSERT_TRUE(rw.lastCheckedNdefSize_ == 0);
    ASSERT_TRUE(rw.lastCheckedNdefMaxSize_ == 0);
}

/**
 * @tc.name: TagStateTransitions001
 * @tc.desc: Test TagNciAdapterRw activation state transitions.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, TagStateTransitions001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    rw.SetTagActivated();
    ASSERT_TRUE(rw.GetTagState() == TagNciAdapterRw::ACTIVE);
    rw.SetTagDeactivated(true);
    ASSERT_TRUE(rw.GetTagState() == TagNciAdapterRw::SLEEP);
    rw.SetTagDeactivated(false);
    ASSERT_TRUE(rw.GetTagState() == TagNciAdapterRw::IDLE);
}

/**
 * @tc.name: DisconnectInactive001
 * @tc.desc: Test TagNciAdapterRw Disconnect returns OK when the tag is inactive.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, DisconnectInactive001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    rw.SetTagDeactivated(false);
    ASSERT_TRUE(rw.Disconnect());
}

/**
 * @tc.name: ReconnectInactive001
 * @tc.desc: Test TagNciAdapterRw Reconnect returns false when the tag is inactive.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, ReconnectInactive001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    rw.SetTagDeactivated(false);
    ASSERT_FALSE(rw.Reconnect());
}

/**
 * @tc.name: IsTagFieldOnInactive001
 * @tc.desc: Test TagNciAdapterRw IsTagFieldOn returns false when the tag is inactive.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, IsTagFieldOnInactive001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    rw.SetTagDeactivated(false);
    ASSERT_FALSE(rw.IsTagFieldOn());
}

/**
 * @tc.name: IsTagActiveWhileNfcInactive001
 * @tc.desc: Test TagNciAdapterRw IsTagActive returns false when NFC is not active.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, IsTagActiveWhileNfcInactive001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    rw.SetTagActivated();
    ASSERT_FALSE(rw.IsTagActive());
}

/**
 * @tc.name: HandleTranceiveData001
 * @tc.desc: Test TagNciAdapterRw HandleTranceiveData accumulates data while in transceive.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, HandleTranceiveData001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();
    common.connectedProtocol_ = NCI_PROTOCOL_UNKNOWN;
    common.isLegacyMifareReader_ = false;
    uint8_t data[2] = {0x01, 0x02};

    rw.receivedData_.clear();
    rw.isInTransceive_ = false;
    rw.HandleTranceiveData(NFA_STATUS_OK, data, sizeof(data));
    ASSERT_TRUE(rw.receivedData_.empty());

    rw.isInTransceive_ = true;
    rw.HandleTranceiveData(NFA_STATUS_OK, data, sizeof(data));
    ASSERT_TRUE(rw.receivedData_.size() == sizeof(data));

    rw.receivedData_.clear();
    rw.HandleTranceiveData(NFA_STATUS_CONTINUE, data, sizeof(data));
    ASSERT_TRUE(rw.receivedData_.size() == sizeof(data));

    rw.receivedData_.clear();
    rw.HandleTranceiveData(NFA_STATUS_FAILED, data, sizeof(data));
    ASSERT_TRUE(rw.receivedData_.empty());
    rw.isInTransceive_ = false;
}

/**
 * @tc.name: HandleDeactivatedResult001
 * @tc.desc: Test TagNciAdapterRw HandleDeactivatedResult resets tag data.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, HandleDeactivatedResult001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();
    common.tagTechList_.push_back(1);
    rw.HandleDeactivatedResult(NFA_DEACTIVATE_TYPE_DISCOVERY);
    ASSERT_TRUE(common.tagTechList_.empty());
    ASSERT_TRUE(common.connectedProtocol_ == NFC_PROTOCOL_UNKNOWN);
}

/**
 * @tc.name: IsTagDeactivating001
 * @tc.desc: Test TagNciAdapterRw IsTagDeactivating reflects the waiting flag.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, IsTagDeactivating001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    rw.isWaitingDeactRst_ = false;
    ASSERT_FALSE(rw.IsTagDeactivating());
    rw.isWaitingDeactRst_ = true;
    ASSERT_TRUE(rw.IsTagDeactivating());
    rw.isWaitingDeactRst_ = false;
}

/**
 * @tc.name: IsMultiMFCTag001
 * @tc.desc: Test TagNciAdapterRw IsMultiMFCTag requires multi-tag and MIFARE protocol.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, IsMultiMFCTag001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();
    common.isMultiTag_ = true;
    common.connectedProtocol_ = NFC_PROTOCOL_MIFARE;
    ASSERT_TRUE(rw.IsMultiMFCTag());
    common.connectedProtocol_ = NCI_PROTOCOL_UNKNOWN;
    ASSERT_FALSE(rw.IsMultiMFCTag());
    common.isMultiTag_ = false;
}

/**
 * @tc.name: AbortWait001
 * @tc.desc: Test TagNciAdapterRw AbortWait keeps tag state while clearing connection info.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, AbortWait001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();
    rw.SetTagActivated();
    rw.AbortWait();
    ASSERT_TRUE(rw.GetTagState() == TagNciAdapterRw::ACTIVE);
    ASSERT_TRUE(common.connectedProtocol_ == NFC_PROTOCOL_UNKNOWN);
}
/**
 * @tc.name: IsCashbeeCard001
 * @tc.desc: Test TagNciAdapterRw IsCashbeeCard depends on IDLE ISO-DEP type A state.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, IsCashbeeCard001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();
    TagNciAdapterRw::TagState savedState = rw.tagState_;
    uint32_t savedProtocol = common.connectedProtocol_;
    uint32_t savedType = common.connectedType_;

    rw.tagState_ = TagNciAdapterRw::IDLE;
    common.connectedProtocol_ = NFC_PROTOCOL_ISO_DEP;
    common.connectedType_ = NFC_DISCOVERY_TYPE_POLL_A;
    ASSERT_TRUE(rw.IsCashbeeCard());
    common.connectedType_ = NFC_DISCOVERY_TYPE_POLL_B;
    ASSERT_FALSE(rw.IsCashbeeCard());
    common.connectedType_ = NFC_DISCOVERY_TYPE_POLL_A;
    common.connectedProtocol_ = NFA_PROTOCOL_T2T;
    ASSERT_FALSE(rw.IsCashbeeCard());
    common.connectedProtocol_ = NFC_PROTOCOL_ISO_DEP;
    rw.tagState_ = TagNciAdapterRw::SLEEP;
    ASSERT_FALSE(rw.IsCashbeeCard());

    rw.tagState_ = savedState;
    common.connectedProtocol_ = savedProtocol;
    common.connectedType_ = savedType;
}

/**
 * @tc.name: IsT2TNackRsp001
 * @tc.desc: Test TagNciAdapterRw IsT2TNackRsp checks single-byte non-ACK response.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, IsT2TNackRsp001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    uint8_t ack = 0x0A;
    ASSERT_FALSE(rw.IsT2TNackRsp(&ack, 1));
    uint8_t nack = 0x00;
    ASSERT_TRUE(rw.IsT2TNackRsp(&nack, 1));
    uint8_t multi[2] = {0x00, 0x00};
    ASSERT_FALSE(rw.IsT2TNackRsp(multi, 2));
}

/**
 * @tc.name: IsMifareConnected001
 * @tc.desc: Test TagNciAdapterRw IsMifareConnected tracks the connected protocol.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, IsMifareConnected001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();
    uint32_t savedProtocol = common.connectedProtocol_;
    common.connectedProtocol_ = NFC_PROTOCOL_MIFARE;
    ASSERT_TRUE(rw.IsMifareConnected());
    common.connectedProtocol_ = NCI_PROTOCOL_UNKNOWN;
    ASSERT_FALSE(rw.IsMifareConnected());
    common.connectedProtocol_ = savedProtocol;
}

/**
 * @tc.name: IsNdefFormattable001
 * @tc.desc: Test TagNciAdapterRw IsNdefFormattable for each protocol branch.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, IsNdefFormattable001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();
    uint32_t savedProtocol = common.connectedProtocol_;
    bool savedUl = common.isMifareUltralight_;
    bool savedFelica = common.isFelicaLite_;
    bool savedDesfire = common.isMifareDESFire_;

    common.connectedProtocol_ = NFA_PROTOCOL_T1T;
    ASSERT_TRUE(rw.IsNdefFormattable());
    common.connectedProtocol_ = NFA_PROTOCOL_T5T;
    ASSERT_TRUE(rw.IsNdefFormattable());
    common.connectedProtocol_ = NFC_PROTOCOL_MIFARE;
    ASSERT_TRUE(rw.IsNdefFormattable());

    common.connectedProtocol_ = NFA_PROTOCOL_T2T;
    common.isMifareUltralight_ = true;
    ASSERT_TRUE(rw.IsNdefFormattable());
    common.isMifareUltralight_ = false;
    ASSERT_FALSE(rw.IsNdefFormattable());

    common.connectedProtocol_ = NFA_PROTOCOL_T3T;
    common.isFelicaLite_ = true;
    ASSERT_TRUE(rw.IsNdefFormattable());
    common.isFelicaLite_ = false;
    ASSERT_FALSE(rw.IsNdefFormattable());

    common.connectedProtocol_ = NFA_PROTOCOL_ISO_DEP;
    common.isMifareDESFire_ = true;
    rw.SetTagDeactivated(false);
    ASSERT_FALSE(rw.IsNdefFormattable());
    common.isMifareDESFire_ = false;
    ASSERT_FALSE(rw.IsNdefFormattable());

    common.connectedProtocol_ = NCI_PROTOCOL_UNKNOWN;
    ASSERT_FALSE(rw.IsNdefFormattable());

    common.connectedProtocol_ = savedProtocol;
    common.isMifareUltralight_ = savedUl;
    common.isFelicaLite_ = savedFelica;
    common.isMifareDESFire_ = savedDesfire;
}

/**
 * @tc.name: IsNdefFormatable001
 * @tc.desc: Test TagNciAdapterRw IsNdefFormatable returns the format flag.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, IsNdefFormatable001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();
    bool saved = common.isNdefFormatSuccess_;
    common.isNdefFormatSuccess_ = true;
    ASSERT_TRUE(rw.IsNdefFormatable());
    common.isNdefFormatSuccess_ = false;
    ASSERT_FALSE(rw.IsNdefFormatable());
    common.isNdefFormatSuccess_ = saved;
}

/**
 * @tc.name: RfDiscLock001
 * @tc.desc: Test TagNciAdapterRw OnRfDiscLock and OffRfDiscLock toggle the mutex.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, RfDiscLock001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    rw.OnRfDiscLock();
    ASSERT_FALSE(rw.rfDiscoveryMutex_.try_lock());
    rw.OffRfDiscLock();
    ASSERT_TRUE(rw.rfDiscoveryMutex_.try_lock());
    rw.rfDiscoveryMutex_.unlock();
}

/**
 * @tc.name: ResetTagFieldOnFlag001
 * @tc.desc: Test TagNciAdapterRw ResetTagFieldOnFlag sets the field-on flag.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, ResetTagFieldOnFlag001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    rw.isTagFieldOn_ = false;
    rw.ResetTagFieldOnFlag();
    ASSERT_TRUE(rw.isTagFieldOn_);
}

/**
 * @tc.name: HandleMfcTransceiveData001
 * @tc.desc: Test TagNciAdapterRw HandleMfcTransceiveData for legacy and non-legacy readers.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, HandleMfcTransceiveData001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();
    bool savedLegacy = common.isLegacyMifareReader_;
    bool savedRspErr = rw.isMfcTransRspErr_;
    TagNciAdapterRw::TagState savedState = rw.tagState_;

    rw.tagState_ = TagNciAdapterRw::IDLE;
    common.isLegacyMifareReader_ = false;
    std::string response = "zz";
    rw.receivedData_.clear();
    rw.receivedData_.push_back(0x01);
    ASSERT_TRUE(rw.HandleMfcTransceiveData(response) == NFA_STATUS_FAILED);

    rw.receivedData_.clear();
    response = "zz";
    ASSERT_TRUE(rw.HandleMfcTransceiveData(response) == NFA_STATUS_OK);
    ASSERT_TRUE(response == "zz");

    common.isLegacyMifareReader_ = true;
    rw.isMfcTransRspErr_ = false;
    rw.receivedData_.clear();
    rw.receivedData_.push_back(0xAB);
    response = "";
    ASSERT_TRUE(rw.HandleMfcTransceiveData(response) == NFA_STATUS_OK);
    ASSERT_TRUE(response == "AB");

    rw.isMfcTransRspErr_ = true;
    rw.receivedData_.clear();
    rw.receivedData_.push_back(0x01);
    ASSERT_TRUE(rw.HandleMfcTransceiveData(response) == NFA_STATUS_FAILED);

    common.isLegacyMifareReader_ = savedLegacy;
    rw.isMfcTransRspErr_ = savedRspErr;
    rw.tagState_ = savedState;
}

/**
 * @tc.name: ConnectInvalid001
 * @tc.desc: Test TagNciAdapterRw Connect rejects out-of-range and inactive tags.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, ConnectInvalid001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    TagNciAdapterRw::TagState savedState = rw.tagState_;
    ASSERT_TRUE(rw.Connect(1000) == NFA_STATUS_FAILED);
    rw.SetTagActivated();
    ASSERT_TRUE(rw.Connect(0) == NFA_STATUS_FAILED);
    rw.tagState_ = savedState;
}

/**
 * @tc.name: TransceiveInactive001
 * @tc.desc: Test TagNciAdapterRw Transceive returns busy when the tag is inactive.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, TransceiveInactive001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    rw.SetTagDeactivated(false);
    std::string request = "00A4";
    std::string response;
    ASSERT_TRUE(rw.Transceive(request, response) == NFA_STATUS_BUSY);
}

/**
 * @tc.name: ReadNdefInactive001
 * @tc.desc: Test TagNciAdapterRw ReadNdef leaves response unchanged when inactive.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, ReadNdefInactive001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    rw.SetTagDeactivated(false);
    std::string response = "orig";
    rw.ReadNdef(response);
    ASSERT_TRUE(response == "orig");
}

/**
 * @tc.name: WriteNdefInactive001
 * @tc.desc: Test TagNciAdapterRw WriteNdef returns false when inactive.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, WriteNdefInactive001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    rw.SetTagDeactivated(false);
    std::string message = "0000";
    ASSERT_FALSE(rw.WriteNdef(message));
}

/**
 * @tc.name: FormatNdefInactive001
 * @tc.desc: Test TagNciAdapterRw FormatNdef returns false when inactive.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, FormatNdefInactive001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    rw.SetTagDeactivated(false);
    ASSERT_FALSE(rw.FormatNdef());
}

/**
 * @tc.name: DetectNdefInfoInactive001
 * @tc.desc: Test TagNciAdapterRw DetectNdefInfo returns false when inactive.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, DetectNdefInfoInactive001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    rw.SetTagDeactivated(false);
    std::vector<int> ndefInfo;
    ASSERT_FALSE(rw.DetectNdefInfo(ndefInfo));
    ASSERT_TRUE(ndefInfo.empty());
}

/**
 * @tc.name: SendRawFrameForHaltPICC001
 * @tc.desc: Test TagNciAdapterRw SendRawFrameForHaltPICC returns OK without halt target.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, SendRawFrameForHaltPICC001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();
    uint32_t savedIface = common.connectedRfIface_;
    uint32_t savedProtocol = common.connectedProtocol_;

    common.connectedRfIface_ = NFA_INTERFACE_ISO_DEP;
    ASSERT_TRUE(rw.SendRawFrameForHaltPICC() == NFA_STATUS_OK);

    common.connectedRfIface_ = NFA_INTERFACE_FRAME;
    common.connectedProtocol_ = NCI_PROTOCOL_UNKNOWN;
    ASSERT_TRUE(rw.SendRawFrameForHaltPICC() == NFA_STATUS_OK);

    common.connectedRfIface_ = savedIface;
    common.connectedProtocol_ = savedProtocol;
}

/**
 * @tc.name: ReselectShortCircuits001
 * @tc.desc: Test TagNciAdapterRw Reselect short-circuit and timeout paths.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, ReselectShortCircuits001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();
    uint32_t savedIface = common.connectedRfIface_;
    bool savedTimeout = common.isNdefReadTimeOut_;
    TagNciAdapterRw::TagState savedState = rw.tagState_;

    common.connectedRfIface_ = NFA_INTERFACE_FRAME;
    ASSERT_TRUE(rw.Reselect(NFA_INTERFACE_FRAME, true));

    common.isNdefReadTimeOut_ = true;
    common.connectedRfIface_ = NFA_INTERFACE_ISO_DEP;
    ASSERT_FALSE(rw.Reselect(NFA_INTERFACE_ISO_DEP, false));
    ASSERT_TRUE(rw.GetTagState() == TagNciAdapterRw::INACTIVE);

    common.isNdefReadTimeOut_ = false;
    rw.tagState_ = TagNciAdapterRw::IDLE;
    ASSERT_FALSE(rw.Reselect(NFA_INTERFACE_ISO_DEP, false));

    common.connectedRfIface_ = savedIface;
    common.isNdefReadTimeOut_ = savedTimeout;
    rw.tagState_ = savedState;
}

/**
 * @tc.name: DeactiveForReselect001
 * @tc.desc: Test TagNciAdapterRw DeactiveForReselect fails without NFA stack.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, DeactiveForReselect001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    bool savedCashbee = rw.isCashbee_;
    bool savedWaiting = rw.isWaitingDeactRst_;
    rw.isCashbee_ = false;
    ASSERT_FALSE(rw.DeactiveForReselect());
    rw.isCashbee_ = true;
    ASSERT_FALSE(rw.DeactiveForReselect());
    rw.isCashbee_ = savedCashbee;
    rw.isWaitingDeactRst_ = savedWaiting;
}

/**
 * @tc.name: SelectCard001
 * @tc.desc: Test TagNciAdapterRw SelectCard fails without NFA stack.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, SelectCard001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();
    bool savedCashbee = rw.isCashbee_;
    bool savedDhReq = common.isIsoDepDhReqFailed_;
    bool savedReconnecting = common.isReconnecting_;
    bool savedSwitching = common.isSwitchingRfIface_;
    uint32_t savedIdx = common.connectedTechIdx_;
    std::vector<uint32_t> savedDiscId = common.tagRfDiscIdList_;
    std::vector<uint32_t> savedProtocols = common.tagRfProtocols_;

    common.tagRfDiscIdList_ = {0};
    common.tagRfProtocols_ = {0};
    common.connectedTechIdx_ = 0;
    rw.isCashbee_ = false;
    ASSERT_TRUE(rw.SelectCard(NFA_INTERFACE_ISO_DEP) == NFA_STATUS_FAILED);
    rw.isCashbee_ = true;
    common.isIsoDepDhReqFailed_ = false;
    ASSERT_TRUE(rw.SelectCard(NFA_INTERFACE_ISO_DEP) == NFA_STATUS_FAILED);

    rw.isCashbee_ = savedCashbee;
    common.isIsoDepDhReqFailed_ = savedDhReq;
    common.isReconnecting_ = savedReconnecting;
    common.isSwitchingRfIface_ = savedSwitching;
    common.connectedTechIdx_ = savedIdx;
    common.tagRfDiscIdList_ = savedDiscId;
    common.tagRfProtocols_ = savedProtocols;
}

/**
 * @tc.name: RetryToWaitSuccess001
 * @tc.desc: Test TagNciAdapterRw RetryToWaitSuccess for inactive and reconnected states.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, RetryToWaitSuccess001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();
    bool savedMultiTag = common.isMultiTag_;
    bool savedMultiSupported = common.isMultiTagSupported_;
    bool savedMultiProto = common.isMultiProtoMFC_;
    bool savedReconnected = common.isReconnected_;
    bool savedReconnecting = common.isReconnecting_;
    bool savedCashbee = rw.isCashbee_;
    uint32_t savedDiscRst = common.discRstEvtNum_;
    uint32_t savedProtocol = common.connectedProtocol_;
    TagNciAdapterRw::TagState savedState = rw.tagState_;

    common.isMultiTag_ = true;
    common.isMultiTagSupported_ = true;
    common.connectedProtocol_ = NFC_PROTOCOL_MIFARE;
    common.isMultiProtoMFC_ = false;
    common.isReconnected_ = false;
    common.isReconnecting_ = false;
    common.discRstEvtNum_ = 5;
    rw.tagState_ = TagNciAdapterRw::IDLE;
    ASSERT_TRUE(rw.RetryToWaitSuccess(NFA_INTERFACE_ISO_DEP) == NFA_STATUS_FAILED);
    ASSERT_TRUE(common.isMultiProtoMFC_);
    ASSERT_TRUE(common.discRstEvtNum_ == 0);

    common.isReconnected_ = true;
    common.isReconnecting_ = false;
    rw.tagState_ = TagNciAdapterRw::ACTIVE;
    rw.isCashbee_ = false;
    ASSERT_TRUE(rw.RetryToWaitSuccess(NFA_INTERFACE_ISO_DEP) == NFA_STATUS_OK);

    common.isMultiTag_ = savedMultiTag;
    common.isMultiTagSupported_ = savedMultiSupported;
    common.isMultiProtoMFC_ = savedMultiProto;
    common.isReconnected_ = savedReconnected;
    common.isReconnecting_ = savedReconnecting;
    common.discRstEvtNum_ = savedDiscRst;
    common.connectedProtocol_ = savedProtocol;
    rw.isCashbee_ = savedCashbee;
    rw.tagState_ = savedState;
}

/**
 * @tc.name: RetryThreeTimes001
 * @tc.desc: Test TagNciAdapterRw RetryThreeTimes stops once reconnected.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, RetryThreeTimes001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();
    bool savedReconnected = common.isReconnected_;
    common.isReconnected_ = true;
    rw.RetryThreeTimes(0);
    ASSERT_TRUE(common.isReconnected_);
    common.isReconnected_ = savedReconnected;
}

/**
 * @tc.name: SetReadOnly001
 * @tc.desc: Test TagNciAdapterRw SetReadOnly fails without a selected tag.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterRwTest, SetReadOnly001, TestSize.Level1)
{
    TagNciAdapterRw &rw = TagNciAdapterRw::GetInstance();
    ASSERT_FALSE(rw.SetReadOnly());
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
