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
#include "rw_int.h"
#include "tag_native_impl.h"
#include "tag_nci_adapter_common.h"
#include "tag_nci_adapter_ntf.h"
#include "tag_nci_adapter_rw.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class TestNtfTagListener : public NCI::INciTagInterface::ITagListener {
public:
    void OnTagDiscovered(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        discovered_ = true;
    }

    void OnTagLost(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        lost_ = true;
    }

    bool discovered_ = false;
    bool lost_ = false;
};

class TagNciAdapterNtfTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();

    static void ResetCommonTagData();
};

void TagNciAdapterNtfTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase TagNciAdapterNtfTest." << std::endl;
}

void TagNciAdapterNtfTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase TagNciAdapterNtfTest." << std::endl;
}

void TagNciAdapterNtfTest::SetUp()
{
    std::cout << " SetUp TagNciAdapterNtfTest." << std::endl;
}

void TagNciAdapterNtfTest::TearDown()
{
    std::cout << " TearDown TagNciAdapterNtfTest." << std::endl;
}

void TagNciAdapterNtfTest::ResetCommonTagData()
{
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    common.tagTechList_.clear();
    common.tagRfDiscIdList_.clear();
    common.tagRfProtocols_.clear();
    common.tagPollBytes_.clear();
    common.tagActivatedBytes_.clear();
    common.techListIndex_ = 0;
    common.multiTagTmpTechIdx_ = 0;
}

/**
 * @tc.name: GetInstance001
 * @tc.desc: Test TagNciAdapterNtf GetInstance return same singleton.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, GetInstance001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterNtf &instance2 = NCI::TagNciAdapterNtf::GetInstance();
    ASSERT_TRUE(&instance == &instance2);
}

/**
 * @tc.name: IsDiscType001
 * @tc.desc: Test TagNciAdapterNtf IsDiscTypeA BFV with each discovery type.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, IsDiscType001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    ASSERT_TRUE(instance.IsDiscTypeA(NCI_DISCOVERY_TYPE_POLL_A) == true);
    ASSERT_TRUE(instance.IsDiscTypeA(NCI_DISCOVERY_TYPE_POLL_A_ACTIVE) == true);
    ASSERT_TRUE(instance.IsDiscTypeA(NCI_DISCOVERY_TYPE_LISTEN_A) == true);
    ASSERT_TRUE(instance.IsDiscTypeA(NCI_DISCOVERY_TYPE_LISTEN_A_ACTIVE) == true);
    ASSERT_TRUE(instance.IsDiscTypeA(NCI_DISCOVERY_TYPE_POLL_B) == false);
    ASSERT_TRUE(instance.IsDiscTypeB(NCI_DISCOVERY_TYPE_POLL_B) == true);
    ASSERT_TRUE(instance.IsDiscTypeB(NFC_DISCOVERY_TYPE_POLL_B_PRIME) == true);
    ASSERT_TRUE(instance.IsDiscTypeB(NCI_DISCOVERY_TYPE_LISTEN_B) == true);
    ASSERT_TRUE(instance.IsDiscTypeB(NFC_DISCOVERY_TYPE_LISTEN_B_PRIME) == true);
    ASSERT_TRUE(instance.IsDiscTypeB(NCI_DISCOVERY_TYPE_POLL_A) == false);
    ASSERT_TRUE(instance.IsDiscTypeF(NCI_DISCOVERY_TYPE_POLL_F) == true);
    ASSERT_TRUE(instance.IsDiscTypeF(NCI_DISCOVERY_TYPE_POLL_F_ACTIVE) == true);
    ASSERT_TRUE(instance.IsDiscTypeF(NCI_DISCOVERY_TYPE_LISTEN_F) == true);
    ASSERT_TRUE(instance.IsDiscTypeF(NCI_DISCOVERY_TYPE_LISTEN_F_ACTIVE) == true);
    ASSERT_TRUE(instance.IsDiscTypeF(NCI_DISCOVERY_TYPE_POLL_A) == false);
    ASSERT_TRUE(instance.IsDiscTypeV(NCI_DISCOVERY_TYPE_POLL_V) == true);
    ASSERT_TRUE(instance.IsDiscTypeV(NCI_DISCOVERY_TYPE_LISTEN_ISO15693) == true);
    ASSERT_TRUE(instance.IsDiscTypeV(NCI_DISCOVERY_TYPE_POLL_A) == false);
}

/**
 * @tc.name: SetCurrRfMode001
 * @tc.desc: Test TagNciAdapterNtf SetCurrRfMode map discovery type to target type.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, SetCurrRfMode001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    uint32_t savedType = common.connectedType_;
    instance.SetCurrRfMode(NCI_DISCOVERY_TYPE_POLL_A);
    ASSERT_TRUE(common.connectedType_ == NCI::TagNciAdapterCommon::TARGET_TYPE_ISO14443_3A);
    instance.SetCurrRfMode(NCI_DISCOVERY_TYPE_POLL_A_ACTIVE);
    ASSERT_TRUE(common.connectedType_ == NCI::TagNciAdapterCommon::TARGET_TYPE_ISO14443_3A);
    instance.SetCurrRfMode(NCI_DISCOVERY_TYPE_POLL_B);
    ASSERT_TRUE(common.connectedType_ == NCI::TagNciAdapterCommon::TARGET_TYPE_ISO14443_3B);
    instance.SetCurrRfMode(NFC_DISCOVERY_TYPE_POLL_B_PRIME);
    ASSERT_TRUE(common.connectedType_ == NCI::TagNciAdapterCommon::TARGET_TYPE_ISO14443_3B);
    instance.SetCurrRfMode(NCI_DISCOVERY_TYPE_POLL_F);
    ASSERT_TRUE(common.connectedType_ == NCI::TagNciAdapterCommon::TARGET_TYPE_ISO14443_3B);
    common.connectedType_ = savedType;
}

/**
 * @tc.name: IsExpectedActRfProtocol001
 * @tc.desc: Test TagNciAdapterNtf IsExpectedActRfProtocol with same and different protocol.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, IsExpectedActRfProtocol001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    uint32_t savedProtocol = common.connectedProtocol_;
    common.connectedProtocol_ = NFC_PROTOCOL_UNKNOWN;
    ASSERT_TRUE(instance.IsExpectedActRfProtocol(NFA_PROTOCOL_T2T) == true);
    common.connectedProtocol_ = NFA_PROTOCOL_T2T;
    ASSERT_TRUE(instance.IsExpectedActRfProtocol(NFA_PROTOCOL_T2T) == true);
    ASSERT_TRUE(instance.IsExpectedActRfProtocol(NFA_PROTOCOL_ISO_DEP) == false);
    common.connectedProtocol_ = savedProtocol;
}

/**
 * @tc.name: SetCurrRfProtocolInterface001
 * @tc.desc: Test TagNciAdapterNtf SetCurrRfProtocol and SetCurrRfInterface.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, SetCurrRfProtocolInterface001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    uint32_t savedProtocol = common.connectedProtocol_;
    uint32_t savedIface = common.connectedRfIface_;
    instance.SetCurrRfProtocol(NFA_PROTOCOL_ISO_DEP);
    ASSERT_TRUE(common.connectedProtocol_ == NFA_PROTOCOL_ISO_DEP);
    instance.SetCurrRfInterface(NFA_INTERFACE_FRAME);
    ASSERT_TRUE(common.connectedRfIface_ == NFA_INTERFACE_FRAME);
    common.connectedProtocol_ = savedProtocol;
    common.connectedRfIface_ = savedIface;
}

/**
 * @tc.name: SetNfcID0ForTypeB001
 * @tc.desc: Test TagNciAdapterNtf SetNfcID0ForTypeB copy four bytes.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, SetNfcID0ForTypeB001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    uint8_t nfcID0[4] = {0x11, 0x22, 0x33, 0x44};
    instance.SetNfcID0ForTypeB(nfcID0);
    ASSERT_TRUE(common.nfcID0_[0] == 0x11);
    ASSERT_TRUE(common.nfcID0_[3] == 0x44);
}

/**
 * @tc.name: SetDiscRstEvtNum001
 * @tc.desc: Test TagNciAdapterNtf SetDiscRstEvtNum with valid and invalid number.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, SetDiscRstEvtNum001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    instance.SetDiscRstEvtNum(3);
    ASSERT_TRUE(instance.GetDiscRstEvtNum() == 3);
    instance.SetDiscRstEvtNum(100);
    ASSERT_TRUE(instance.GetDiscRstEvtNum() == 3);
    instance.SetDiscRstEvtNum(0);
    ASSERT_TRUE(instance.GetDiscRstEvtNum() == 0);
}

/**
 * @tc.name: SetIsMultiTag001
 * @tc.desc: Test TagNciAdapterNtf SetIsMultiTag with multi tag supported flag.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, SetIsMultiTag001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    bool savedSupported = common.isMultiTagSupported_;
    bool savedMultiTag = common.isMultiTag_;
    common.isMultiTagSupported_ = false;
    instance.SetIsMultiTag(true);
    ASSERT_TRUE(instance.GetIsMultiTag() == false);
    common.isMultiTagSupported_ = true;
    instance.SetIsMultiTag(true);
    ASSERT_TRUE(instance.GetIsMultiTag() == true);
    common.isMultiTagSupported_ = savedSupported;
    common.isMultiTag_ = savedMultiTag;
}

/**
 * @tc.name: HandleReadComplete001
 * @tc.desc: Test TagNciAdapterNtf HandleReadComplete with idle reading and fail status.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, HandleReadComplete001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    bool savedReading = common.isNdefReading_;
    bool savedTimeOut = common.isNdefReadTimeOut_;
    common.isNdefReading_ = false;
    instance.HandleReadComplete(NFA_STATUS_OK);
    ASSERT_TRUE(common.isNdefReadTimeOut_ == savedTimeOut);
    common.isNdefReading_ = true;
    common.isNdefReadTimeOut_ = false;
    instance.HandleReadComplete(NFA_STATUS_OK);
    ASSERT_TRUE(common.isNdefReadTimeOut_ == false);
    instance.HandleReadComplete(NFA_STATUS_FAILED);
    ASSERT_TRUE(common.isNdefReadTimeOut_ == true);
    common.isNdefReading_ = savedReading;
    common.isNdefReadTimeOut_ = savedTimeOut;
}

/**
 * @tc.name: HandleWriteFormatComplete001
 * @tc.desc: Test TagNciAdapterNtf HandleWriteComplete and HandleFormatComplete flags.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, HandleWriteFormatComplete001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    bool savedWrite = common.isNdefWriteSuccess_;
    bool savedFormat = common.isNdefFormatSuccess_;
    instance.HandleWriteComplete(NFA_STATUS_OK);
    ASSERT_TRUE(common.isNdefWriteSuccess_ == true);
    instance.HandleWriteComplete(NFA_STATUS_FAILED);
    ASSERT_TRUE(common.isNdefWriteSuccess_ == false);
    instance.HandleFormatComplete(NFA_STATUS_OK);
    ASSERT_TRUE(common.isNdefFormatSuccess_ == true);
    instance.HandleFormatComplete(NFA_STATUS_FAILED);
    ASSERT_TRUE(common.isNdefFormatSuccess_ == false);
    common.isNdefWriteSuccess_ = savedWrite;
    common.isNdefFormatSuccess_ = savedFormat;
}

/**
 * @tc.name: SetConnectStatus001
 * @tc.desc: Test TagNciAdapterNtf SetConnectStatus update reconnect state.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, SetConnectStatus001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    bool savedReconnecting = common.isReconnecting_;
    bool savedReconnected = common.isReconnected_;
    common.isReconnecting_ = true;
    common.isReconnected_ = false;
    instance.SetConnectStatus(true);
    ASSERT_TRUE(common.isReconnecting_ == false);
    ASSERT_TRUE(common.isReconnected_ == true);
    common.isReconnecting_ = savedReconnecting;
    common.isReconnected_ = savedReconnected;
}

/**
 * @tc.name: HandleSelectResult001
 * @tc.desc: Test TagNciAdapterNtf HandleSelectResult with ok and failed status.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, HandleSelectResult001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    bool savedSwitching = common.isSwitchingRfIface_;
    bool savedReconnecting = common.isReconnecting_;
    common.isSwitchingRfIface_ = false;
    instance.HandleSelectResult(NFA_STATUS_OK);
    ASSERT_TRUE(common.isReconnecting_ == savedReconnecting);
    common.isSwitchingRfIface_ = true;
    instance.HandleSelectResult(NFA_STATUS_FAILED);
    ASSERT_TRUE(common.isSwitchingRfIface_ == true);
    common.isSwitchingRfIface_ = savedSwitching;
    common.isReconnecting_ = savedReconnecting;
}

/**
 * @tc.name: TagStateDelegation001
 * @tc.desc: Test TagNciAdapterNtf tag state delegation to rw adapter.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, TagStateDelegation001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    instance.SetTagActivated();
    ASSERT_TRUE(NCI::TagNciAdapterRw::GetInstance().GetTagState() == NCI::TagNciAdapterRw::ACTIVE);
    instance.SetTagDeactivated(true);
    ASSERT_TRUE(NCI::TagNciAdapterRw::GetInstance().GetTagState() == NCI::TagNciAdapterRw::SLEEP);
    instance.SetTagDeactivated(false);
    ASSERT_TRUE(NCI::TagNciAdapterRw::GetInstance().GetTagState() == NCI::TagNciAdapterRw::IDLE);
}

/**
 * @tc.name: IsReconnectingIsSwitching001
 * @tc.desc: Test TagNciAdapterNtf IsReconnecting and IsSwitchingRfIface flags.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, IsReconnectingIsSwitching001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    bool savedReconnecting = common.isReconnecting_;
    bool savedSwitching = common.isSwitchingRfIface_;
    common.isReconnecting_ = true;
    ASSERT_TRUE(instance.IsReconnecting() == true);
    common.isReconnecting_ = false;
    ASSERT_TRUE(instance.IsReconnecting() == false);
    common.isSwitchingRfIface_ = true;
    ASSERT_TRUE(instance.IsSwitchingRfIface() == true);
    common.isSwitchingRfIface_ = false;
    ASSERT_TRUE(instance.IsSwitchingRfIface() == false);
    common.isReconnecting_ = savedReconnecting;
    common.isSwitchingRfIface_ = savedSwitching;
}

/**
 * @tc.name: NdefCallback001
 * @tc.desc: Test TagNciAdapterNtf NdefCallback with register data and unknown events.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, NdefCallback001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    std::string savedReadData = common.readNdefData_;
    tNFA_NDEF_EVT_DATA eventData {};
    eventData.ndef_reg.ndef_type_handle = 0x1234;
    instance.NdefCallback(NFA_NDEF_REGISTER_EVT, &eventData);
    ASSERT_TRUE(instance.ndefTypeHandle_ == 0x1234);
    uint8_t ndefBuf[2] = {0xAB, 0xCD};
    eventData.ndef_data.p_data = ndefBuf;
    eventData.ndef_data.len = sizeof(ndefBuf);
    instance.NdefCallback(NFA_NDEF_DATA_EVT, &eventData);
    ASSERT_TRUE(common.readNdefData_ == "ABCD");
    instance.NdefCallback(0x7F, &eventData);
    common.readNdefData_ = savedReadData;
}

/**
 * @tc.name: RegisterNdefHandler001
 * @tc.desc: Test TagNciAdapterNtf RegisterNdefHandler reset handle invalid.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, RegisterNdefHandler001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    instance.RegisterNdefHandler();
    ASSERT_TRUE(instance.ndefTypeHandle_ == NFA_HANDLE_INVALID);
}

/**
 * @tc.name: GetT1tMaxMessageSize001
 * @tc.desc: Test TagNciAdapterNtf GetT1tMaxMessageSize with t1t header rom bytes.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, GetT1tMaxMessageSize001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    tNFA_ACTIVATED activated {};
    activated.activate_ntf.protocol = NFA_PROTOCOL_T2T;
    ASSERT_TRUE(instance.GetT1tMaxMessageSize(activated) == 0);
    activated.activate_ntf.protocol = NFC_PROTOCOL_T1T;
    activated.params.t1t.hr[0] = RW_T1T_IS_TOPAZ96;
    ASSERT_TRUE(instance.GetT1tMaxMessageSize(activated) == 90);
    activated.params.t1t.hr[0] = RW_T1T_IS_TOPAZ512;
    ASSERT_TRUE(instance.GetT1tMaxMessageSize(activated) == 462);
    activated.params.t1t.hr[0] = 0x00;
    ASSERT_TRUE(instance.GetT1tMaxMessageSize(activated) == 0);
}

/**
 * @tc.name: GetTechFromData001
 * @tc.desc: Test TagNciAdapterNtf GetTechFromData with each supported protocol.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, GetTechFromData001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    tNFA_ACTIVATED activated {};
    activated.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_A;
    activated.activate_ntf.rf_disc_id = 1;
    ResetCommonTagData();
    activated.activate_ntf.protocol = NCI_PROTOCOL_T1T;
    instance.GetTechFromData(activated);
    ASSERT_TRUE(common.tagTechList_.size() == 1);
    ASSERT_TRUE(common.tagTechList_[0] == NCI::TagNciAdapterCommon::TARGET_TYPE_ISO14443_3A);
    ResetCommonTagData();
    activated.activate_ntf.protocol = NCI_PROTOCOL_T2T;
    activated.activate_ntf.rf_tech_param.param.pa.nfcid1[0] = MANUFACTURER_ID_NXP;
    activated.activate_ntf.rf_tech_param.param.pa.sel_rsp = SAK_MIFARE_UL_1;
    instance.GetTechFromData(activated);
    ASSERT_TRUE(common.tagTechList_.size() == 2);
    ASSERT_TRUE(common.tagTechList_[1] == NCI::TagNciAdapterCommon::TARGET_TYPE_MIFARE_UL);
    ResetCommonTagData();
    activated.activate_ntf.rf_tech_param.param.pa.nfcid1[0] = 0x00;
    instance.GetTechFromData(activated);
    ASSERT_TRUE(common.tagTechList_.size() == 1);
    ResetCommonTagData();
    activated.activate_ntf.protocol = NCI_PROTOCOL_T3BT;
    instance.GetTechFromData(activated);
    ASSERT_TRUE(common.tagTechList_.size() == 1);
    ASSERT_TRUE(common.tagTechList_[0] == NCI::TagNciAdapterCommon::TARGET_TYPE_ISO14443_3B);
    ResetCommonTagData();
}

/**
 * @tc.name: GetTechFromData002
 * @tc.desc: Test TagNciAdapterNtf GetTechFromData with felica and iso-dep protocols.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, GetTechFromData002, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    tNFA_ACTIVATED activated {};
    activated.activate_ntf.rf_disc_id = 1;
    ResetCommonTagData();
    activated.activate_ntf.protocol = NCI_PROTOCOL_T3T;
    activated.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_F;
    instance.GetTechFromData(activated);
    ASSERT_TRUE(common.tagTechList_.size() == 1);
    ASSERT_TRUE(common.tagTechList_[0] == NCI::TagNciAdapterCommon::TARGET_TYPE_FELICA);
    ResetCommonTagData();
    activated.activate_ntf.protocol = NCI_PROTOCOL_ISO_DEP;
    activated.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_A;
    activated.activate_ntf.intf_param.type = NFC_INTERFACE_ISO_DEP;
    activated.activate_ntf.intf_param.intf_param.pa_iso.fwi = 0;
    instance.GetTechFromData(activated);
    ASSERT_TRUE(common.tagTechList_.size() == 2);
    ASSERT_TRUE(common.tagTechList_[1] == NCI::TagNciAdapterCommon::TARGET_TYPE_ISO14443_3A);
    ResetCommonTagData();
    activated.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_B;
    instance.GetTechFromData(activated);
    ASSERT_TRUE(common.tagTechList_.size() == 2);
    ASSERT_TRUE(common.tagTechList_[1] == NCI::TagNciAdapterCommon::TARGET_TYPE_ISO14443_3B);
    ResetCommonTagData();
}

/**
 * @tc.name: GetTechFromData003
 * @tc.desc: Test TagNciAdapterNtf GetTechFromData with 15693 mifare and unknown protocols.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, GetTechFromData003, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    tNFA_ACTIVATED activated {};
    activated.activate_ntf.rf_disc_id = 1;
    ResetCommonTagData();
    activated.activate_ntf.protocol = NCI_PROTOCOL_15693;
    activated.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_V;
    instance.GetTechFromData(activated);
    ASSERT_TRUE(common.tagTechList_.size() == 1);
    ASSERT_TRUE(common.tagTechList_[0] == NCI::TagNciAdapterCommon::TARGET_TYPE_V);
    ResetCommonTagData();
    activated.activate_ntf.protocol = NFC_PROTOCOL_MIFARE;
    activated.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_A;
    instance.GetTechFromData(activated);
    ASSERT_TRUE(common.tagTechList_.size() == 2);
    ASSERT_TRUE(common.tagTechList_[1] == NCI::TagNciAdapterCommon::TARGET_TYPE_MIFARE_CLASSIC);
    ResetCommonTagData();
    activated.activate_ntf.protocol = static_cast<uint8_t>(0x7F);
    instance.GetTechFromData(activated);
    ASSERT_TRUE(common.tagTechList_.size() == 1);
    ASSERT_TRUE(common.tagTechList_[0] == NCI::TagNciAdapterCommon::TARGET_TYPE_UNKNOWN);
    ResetCommonTagData();
}

/**
 * @tc.name: GetUidFromData001
 * @tc.desc: Test TagNciAdapterNtf GetUidFromData with abfv discovery types.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, GetUidFromData001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    tNFA_ACTIVATED activatedA {};
    activatedA.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_A;
    activatedA.activate_ntf.rf_tech_param.param.pa.nfcid1_len = 2;
    activatedA.activate_ntf.rf_tech_param.param.pa.nfcid1[0] = 0x11;
    activatedA.activate_ntf.rf_tech_param.param.pa.nfcid1[1] = 0x22;
    ASSERT_TRUE(instance.GetUidFromData(activatedA) == "1122");
    tNFA_ACTIVATED activatedB {};
    activatedB.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_B;
    activatedB.activate_ntf.protocol = NFA_PROTOCOL_T3BT;
    activatedB.activate_ntf.rf_tech_param.param.pb.pupiid[0] = 0xAA;
    ASSERT_TRUE(instance.GetUidFromData(activatedB).empty() == false);
    tNFA_ACTIVATED activatedB2 {};
    activatedB2.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_B;
    activatedB2.activate_ntf.protocol = NCI_PROTOCOL_T2T;
    activatedB2.activate_ntf.rf_tech_param.param.pb.nfcid0[0] = 0xBB;
    ASSERT_TRUE(instance.GetUidFromData(activatedB2).empty() == false);
    tNFA_ACTIVATED activatedF {};
    activatedF.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_F;
    activatedF.activate_ntf.rf_tech_param.param.pf.nfcid2[0] = 0xCC;
    ASSERT_TRUE(instance.GetUidFromData(activatedF).empty() == false);
    tNFA_ACTIVATED activatedV {};
    activatedV.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_V;
    activatedV.params.i93.uid[0] = 0xDD;
    ASSERT_TRUE(instance.GetUidFromData(activatedV).empty() == false);
}

/**
 * @tc.name: GetTechPollForTypeB001
 * @tc.desc: Test TagNciAdapterNtf GetTechPollForTypeB with valid and invalid length.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, GetTechPollForTypeB001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    tNFC_RF_TECH_PARAMS techParams {};
    techParams.param.pb.sensb_res_len = 5;
    std::string techPoll = instance.GetTechPollForTypeB(techParams,
        NCI::TagNciAdapterCommon::TARGET_TYPE_ISO14443_3B);
    ASSERT_TRUE(techPoll.empty() == false);
    techParams.param.pb.sensb_res_len = 2;
    techPoll = instance.GetTechPollForTypeB(techParams, NCI::TagNciAdapterCommon::TARGET_TYPE_ISO14443_3B);
    ASSERT_TRUE(techPoll.empty() == true);
    techPoll = instance.GetTechPollForTypeB(techParams, NCI::TagNciAdapterCommon::TARGET_TYPE_ISO14443_3A);
    ASSERT_TRUE(techPoll.empty() == true);
}

/**
 * @tc.name: GetTechPollFromData001
 * @tc.desc: Test TagNciAdapterNtf GetTechPollFromData with poll a and v types.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, GetTechPollFromData001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    ResetCommonTagData();
    tNFA_ACTIVATED activated {};
    activated.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_A;
    activated.activate_ntf.protocol = NCI_PROTOCOL_T2T;
    instance.GetTechFromData(activated);
    instance.GetTechPollFromData(activated);
    ASSERT_TRUE(common.tagPollBytes_.size() == common.tagTechList_.size());
    ASSERT_TRUE(common.tagPollBytes_[0].empty() == false);
    ResetCommonTagData();
}

/**
 * @tc.name: GetTechActFromData001
 * @tc.desc: Test TagNciAdapterNtf GetTechActFromData with each protocol.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, GetTechActFromData001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    ResetCommonTagData();
    tNFA_ACTIVATED activated {};
    activated.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_A;
    activated.activate_ntf.rf_tech_param.param.pa.sel_rsp = 0x40;
    activated.activate_ntf.protocol = NCI_PROTOCOL_T1T;
    instance.GetTechFromData(activated);
    instance.GetTechActFromData(activated);
    ASSERT_TRUE(common.tagActivatedBytes_.size() == 1);
    ASSERT_TRUE(common.tagActivatedBytes_[0] == "40");
    ResetCommonTagData();
    activated.activate_ntf.protocol = NCI_PROTOCOL_T3T;
    instance.GetTechFromData(activated);
    instance.GetTechActFromData(activated);
    ASSERT_TRUE(common.tagActivatedBytes_[0].empty() == true);
    ResetCommonTagData();
    activated.activate_ntf.protocol = NCI_PROTOCOL_15693;
    activated.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_V;
    instance.GetTechFromData(activated);
    instance.GetTechActFromData(activated);
    ASSERT_TRUE(common.tagActivatedBytes_[0].empty() == false);
    ResetCommonTagData();
}

/**
 * @tc.name: ParseSpecTagType001
 * @tc.desc: Test TagNciAdapterNtf ParseSpecTagType detect felica lite mifare and desfire.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, ParseSpecTagType001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    bool savedFelica = common.isFelicaLite_;
    bool savedUl = common.isMifareUltralight_;
    bool savedDesfire = common.isMifareDESFire_;
    common.isFelicaLite_ = false;
    common.isMifareUltralight_ = false;
    common.isMifareDESFire_ = false;
    tNFA_ACTIVATED activated {};
    unsigned short systemCodes[1] = {T3T_SYSTEM_CODE_FELICA_LITE};
    activated.activate_ntf.protocol = NFC_PROTOCOL_T3T;
    activated.params.t3t.num_system_codes = 1;
    activated.params.t3t.p_system_codes = systemCodes;
    instance.ParseSpecTagType(activated);
    ASSERT_TRUE(common.isFelicaLite_ == true);
    activated.activate_ntf.protocol = NCI_PROTOCOL_T2T;
    activated.params.t3t.p_system_codes = nullptr;
    instance.ParseSpecTagType(activated);
    ASSERT_TRUE(common.isFelicaLite_ == true);
    ResetCommonTagData();
    tNFA_ACTIVATED activatedUl {};
    activatedUl.activate_ntf.rf_tech_param.mode = NFC_DISCOVERY_TYPE_POLL_A;
    activatedUl.activate_ntf.rf_tech_param.param.pa.sens_res[0] = ATQA_MIFARE_UL_0;
    activatedUl.activate_ntf.rf_tech_param.param.pa.sens_res[1] = ATQA_MIFARE_UL_1;
    activatedUl.activate_ntf.rf_tech_param.param.pa.sel_rsp = SAK_MIFARE_UL_1;
    activatedUl.activate_ntf.rf_tech_param.param.pa.nfcid1[0] = MANUFACTURER_ID_NXP;
    instance.ParseSpecTagType(activatedUl);
    ASSERT_TRUE(common.isMifareUltralight_ == true);
    tNFA_ACTIVATED activatedDesfire {};
    activatedDesfire.activate_ntf.rf_tech_param.mode = NFC_DISCOVERY_TYPE_POLL_A;
    activatedDesfire.activate_ntf.rf_tech_param.param.pa.sens_res[0] = ATQA_MIFARE_DESFIRE_0;
    activatedDesfire.activate_ntf.rf_tech_param.param.pa.sens_res[1] = ATQA_MIFARE_DESFIRE_1;
    activatedDesfire.activate_ntf.rf_tech_param.param.pa.sel_rsp = SAK_MIFARE_DESFIRE;
    instance.ParseSpecTagType(activatedDesfire);
    ASSERT_TRUE(common.isMifareDESFire_ == true);
    common.isFelicaLite_ = savedFelica;
    common.isMifareUltralight_ = savedUl;
    common.isMifareDESFire_ = savedDesfire;
}

/**
 * @tc.name: BuildTagInfo001
 * @tc.desc: Test TagNciAdapterNtf BuildTagInfo build tag host and notify listener.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, BuildTagInfo001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    std::shared_ptr<TestNtfTagListener> tagListener = std::make_shared<TestNtfTagListener>();
    NCI::TagNativeImpl::GetInstance().SetTagListener(tagListener);
    ResetCommonTagData();
    tNFA_ACTIVATED activated {};
    activated.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_A;
    activated.activate_ntf.rf_tech_param.param.pa.nfcid1_len = 2;
    activated.activate_ntf.rf_tech_param.param.pa.nfcid1[0] = 0x11;
    activated.activate_ntf.rf_tech_param.param.pa.nfcid1[1] = 0x22;
    activated.activate_ntf.protocol = NCI_PROTOCOL_T2T;
    activated.activate_ntf.rf_disc_id = 6;
    instance.GetTechFromData(activated);
    common.discRstEvtNum_ = 0;
    instance.BuildTagInfo(activated);
    ASSERT_TRUE(tagListener->discovered_ == true);
    ASSERT_TRUE(NCI::TagNativeImpl::GetInstance().GetTag(6).lock() != nullptr);
    NCI::TagNativeImpl::GetInstance().OnTagLost(6);
    ResetCommonTagData();
}

/**
 * @tc.name: HandleDiscResult001
 * @tc.desc: Test TagNciAdapterNtf HandleDiscResult with null and invalid inputs.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, HandleDiscResult001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    uint32_t savedIndex = common.discNtfIndex_;
    instance.HandleDiscResult(nullptr);
    ASSERT_TRUE(common.discNtfIndex_ == savedIndex);
    tNFA_CONN_EVT_DATA eventData {};
    eventData.disc_result.status = NFA_STATUS_FAILED;
    instance.HandleDiscResult(&eventData);
    ASSERT_TRUE(common.discNtfIndex_ == savedIndex);
    eventData.disc_result.status = NFA_STATUS_OK;
    eventData.disc_result.discovery_ntf.rf_disc_id = 1;
    eventData.disc_result.discovery_ntf.protocol = NFA_PROTOCOL_T2T;
    eventData.disc_result.discovery_ntf.more = NCI_DISCOVER_NTF_LAST;
    instance.HandleDiscResult(&eventData);
    ASSERT_TRUE(common.discNtfIndex_ == savedIndex + 1);
    common.discNtfIndex_ = savedIndex;
}

/**
 * @tc.name: GetMultiTagTechsFromData001
 * @tc.desc: Test TagNciAdapterNtf GetMultiTagTechsFromData with valid and invalid index.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, GetMultiTagTechsFromData001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    uint32_t savedIndex = common.discNtfIndex_;
    uint32_t savedEvtNum = common.discRstEvtNum_;
    tNFA_DISC_RESULT discoveryData {};
    discoveryData.discovery_ntf.rf_disc_id = 2;
    discoveryData.discovery_ntf.protocol = NFA_PROTOCOL_ISO_DEP;
    common.discRstEvtNum_ = 0;
    common.multiTagDiscId_.clear();
    common.multiTagDiscProtocol_.clear();
    instance.GetMultiTagTechsFromData(discoveryData);
    ASSERT_TRUE(common.discNtfIndex_ == savedIndex + 1);
    common.discRstEvtNum_ = 100;
    instance.GetMultiTagTechsFromData(discoveryData);
    ASSERT_TRUE(common.discNtfIndex_ == savedIndex + 1);
    common.discNtfIndex_ = savedIndex;
    common.discRstEvtNum_ = savedEvtNum;
}

/**
 * @tc.name: SelectTheFirstTag001
 * @tc.desc: Test TagNciAdapterNtf SelectTheFirstTag with empty and filled lists.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, SelectTheFirstTag001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    uint32_t savedIndex = common.discNtfIndex_;
    uint32_t savedSelected = common.selectedTagIdx_;
    std::vector<int> savedDiscId = common.multiTagDiscId_;
    std::vector<int> savedProtocol = common.multiTagDiscProtocol_;
    common.discNtfIndex_ = 0;
    instance.SelectTheFirstTag();
    ASSERT_TRUE(common.selectedTagIdx_ == savedSelected);
    common.multiTagDiscId_ = {1};
    common.multiTagDiscProtocol_ = {NFA_PROTOCOL_T2T};
    common.discNtfIndex_ = 1;
    instance.SelectTheFirstTag();
    common.discNtfIndex_ = savedIndex;
    common.selectedTagIdx_ = savedSelected;
    common.multiTagDiscId_ = savedDiscId;
    common.multiTagDiscProtocol_ = savedProtocol;
}

/**
 * @tc.name: SelectTheNextTag001
 * @tc.desc: Test TagNciAdapterNtf SelectTheNextTag with no remaining tag.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, SelectTheNextTag001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    uint32_t savedEvtNum = common.discRstEvtNum_;
    common.discRstEvtNum_ = 0;
    instance.SelectTheNextTag();
    ASSERT_TRUE(common.discRstEvtNum_ == 0);
    common.discRstEvtNum_ = savedEvtNum;
}

/**
 * @tc.name: GetRfInterface001
 * @tc.desc: Test TagNciAdapterNtf GetRfInterface map protocol to interface.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, GetRfInterface001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    ASSERT_TRUE(instance.GetRfInterface(NFA_PROTOCOL_ISO_DEP) == NFA_INTERFACE_ISO_DEP);
    ASSERT_TRUE(instance.GetRfInterface(NFA_PROTOCOL_MIFARE) == NFA_INTERFACE_MIFARE);
    ASSERT_TRUE(instance.GetRfInterface(NFA_PROTOCOL_T2T) == NFA_INTERFACE_FRAME);
}

/**
 * @tc.name: DoSelectForMultiTag001
 * @tc.desc: Test TagNciAdapterNtf DoSelectForMultiTag with invalid index.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, DoSelectForMultiTag001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    ASSERT_TRUE(instance.DoSelectForMultiTag(0xFF) == NFA_STATUS_FAILED);
}

/**
 * @tc.name: SkipProtoActivateIfNeed001
 * @tc.desc: Test TagNciAdapterNtf SkipProtoActivateIfNeed with non iso-dep protocol.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, SkipProtoActivateIfNeed001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    ASSERT_TRUE(instance.SkipProtoActivateIfNeed(NFA_PROTOCOL_T2T) == false);
}

/**
 * @tc.name: IsTagDetectedInTimeDiff001
 * @tc.desc: Test TagNciAdapterNtf IsTagDetectedInTimeDiff return true.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, IsTagDetectedInTimeDiff001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    ASSERT_TRUE(instance.IsTagDetectedInTimeDiff(100) == true);
}

/**
 * @tc.name: SetMultiTagData001
 * @tc.desc: Test TagNciAdapterNtf SetMultiTagData with sak13 and mifare protocols.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, SetMultiTagData001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    bool savedMultiProto = common.isMultiProtoMFC_;
    bool savedSkipRead = common.isSkipNdefRead_;
    common.isMultiProtoMFC_ = true;
    common.isSkipNdefRead_ = false;
    tNFC_RESULT_DEVT discNtf {};
    discNtf.rf_tech_param.param.pa.sel_rsp = 0x13;
    instance.SetMultiTagData(discNtf);
    ASSERT_TRUE(common.isSkipNdefRead_ == false);
    discNtf.rf_tech_param.param.pa.sel_rsp = 0x00;
    discNtf.protocol = NFC_PROTOCOL_MIFARE;
    instance.SetMultiTagData(discNtf);
    ASSERT_TRUE(common.isSkipNdefRead_ == true);
    common.isMultiProtoMFC_ = false;
    instance.SetMultiTagData(discNtf);
    ASSERT_TRUE(common.isSkipNdefRead_ == false);
    common.isMultiProtoMFC_ = savedMultiProto;
    common.isSkipNdefRead_ = savedSkipRead;
}

/**
 * @tc.name: Delegation001
 * @tc.desc: Test TagNciAdapterNtf delegation methods to rw adapter.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, Delegation001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    instance.HandleFieldCheckResult(NFA_STATUS_OK);
    ASSERT_TRUE(NCI::TagNciAdapterRw::GetInstance().isTagFieldOn_ == true);
    instance.HandleNdefCheckResult(static_cast<uint8_t>(NFA_STATUS_OK), 1, 0, 2);
    ASSERT_TRUE(NCI::TagNciAdapterRw::GetInstance().isNdefCapable_ == true);
    instance.HandleDeactivatedResult(NFA_DEACTIVATE_TYPE_DISCOVERY);
    ASSERT_TRUE(NCI::TagNciAdapterRw::GetInstance().GetTagState() == NCI::TagNciAdapterRw::IDLE);
    instance.AbortWait();
    ASSERT_TRUE(instance.IsTagDeactivating() == false);
}

/**
 * @tc.name: SetSkipMifareInterface001
 * @tc.desc: Test TagNciAdapterNtf SetSkipMifareInterface set skip flag and event number.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, SetSkipMifareInterface001, TestSize.Level1)
{
    NCI::TagNciAdapterNtf &instance = NCI::TagNciAdapterNtf::GetInstance();
    NCI::TagNciAdapterCommon &common = NCI::TagNciAdapterCommon::GetInstance();
    uint32_t savedEvtNum = common.discRstEvtNum_;
    instance.SetSkipMifareInterface();
    ASSERT_TRUE(instance.isSkipMifareActive_ == true);
    ASSERT_TRUE(common.discRstEvtNum_ == 1);
    instance.isSkipMifareActive_ = false;
    common.discRstEvtNum_ = savedEvtNum;
}
}
}
}
