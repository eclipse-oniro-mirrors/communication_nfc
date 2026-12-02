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
#include <vector>

#include "ndef_utils.h"
#include "nfa_api.h"
#include "nfa_rw_api.h"
#include "nfc_api.h"
#include "nfc_config.h"
#include "nfc_hal_api.h"
#include "nfc_sdk_common.h"
#include "synchronize_event.h"
#include "tag_nci_adapter_common.h"
#include "tag_nci_adapter_rw.h"
#define private public
#include "tag_nci_adapter_ntf.h"
#undef private

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC::NCI;

class TagNciAdapterNtfTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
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

/**
 * @tc.name: IsDiscTypeTest001
 * @tc.desc: Test TagNciAdapterNtf IsDiscTypeA/B/F/V for all discovery types and negatives.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, IsDiscTypeTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    ASSERT_TRUE(ntf.IsDiscTypeA(NCI_DISCOVERY_TYPE_POLL_A));
    ASSERT_TRUE(ntf.IsDiscTypeA(NCI_DISCOVERY_TYPE_POLL_A_ACTIVE));
    ASSERT_TRUE(ntf.IsDiscTypeA(NCI_DISCOVERY_TYPE_LISTEN_A));
    ASSERT_TRUE(ntf.IsDiscTypeA(NCI_DISCOVERY_TYPE_LISTEN_A_ACTIVE));
    ASSERT_FALSE(ntf.IsDiscTypeA(NCI_DISCOVERY_TYPE_POLL_B));

    ASSERT_TRUE(ntf.IsDiscTypeB(NCI_DISCOVERY_TYPE_POLL_B));
    ASSERT_TRUE(ntf.IsDiscTypeB(NFC_DISCOVERY_TYPE_POLL_B_PRIME));
    ASSERT_TRUE(ntf.IsDiscTypeB(NCI_DISCOVERY_TYPE_LISTEN_B));
    ASSERT_TRUE(ntf.IsDiscTypeB(NFC_DISCOVERY_TYPE_LISTEN_B_PRIME));
    ASSERT_FALSE(ntf.IsDiscTypeB(NCI_DISCOVERY_TYPE_POLL_A));

    ASSERT_TRUE(ntf.IsDiscTypeF(NCI_DISCOVERY_TYPE_POLL_F));
    ASSERT_TRUE(ntf.IsDiscTypeF(NCI_DISCOVERY_TYPE_POLL_F_ACTIVE));
    ASSERT_TRUE(ntf.IsDiscTypeF(NCI_DISCOVERY_TYPE_LISTEN_F));
    ASSERT_TRUE(ntf.IsDiscTypeF(NCI_DISCOVERY_TYPE_LISTEN_F_ACTIVE));
    ASSERT_FALSE(ntf.IsDiscTypeF(NCI_DISCOVERY_TYPE_POLL_A));

    ASSERT_TRUE(ntf.IsDiscTypeV(NCI_DISCOVERY_TYPE_POLL_V));
    ASSERT_TRUE(ntf.IsDiscTypeV(NCI_DISCOVERY_TYPE_LISTEN_ISO15693));
    ASSERT_FALSE(ntf.IsDiscTypeV(NCI_DISCOVERY_TYPE_POLL_A));
}

/**
 * @tc.name: SetCurrRfMode001
 * @tc.desc: Test TagNciAdapterNtf SetCurrRfMode maps poll types to target types.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, SetCurrRfMode001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();

    ntf.SetCurrRfMode(NFC_DISCOVERY_TYPE_POLL_A);
    ASSERT_TRUE(common.connectedType_ == TagNciAdapterCommon::TARGET_TYPE_ISO14443_3A);
    ntf.SetCurrRfMode(NFC_DISCOVERY_TYPE_POLL_A_ACTIVE);
    ASSERT_TRUE(common.connectedType_ == TagNciAdapterCommon::TARGET_TYPE_ISO14443_3A);
    ntf.SetCurrRfMode(NFC_DISCOVERY_TYPE_POLL_B);
    ASSERT_TRUE(common.connectedType_ == TagNciAdapterCommon::TARGET_TYPE_ISO14443_3B);
    ntf.SetCurrRfMode(NFC_DISCOVERY_TYPE_POLL_B_PRIME);
    ASSERT_TRUE(common.connectedType_ == TagNciAdapterCommon::TARGET_TYPE_ISO14443_3B);

    common.connectedType_ = TagNciAdapterCommon::TARGET_TYPE_FELICA;
    ntf.SetCurrRfMode(static_cast<uint8_t>(0x7F));
    ASSERT_TRUE(common.connectedType_ == TagNciAdapterCommon::TARGET_TYPE_FELICA);
}

/**
 * @tc.name: IsExpectedActRfProtocol001
 * @tc.desc: Test TagNciAdapterNtf IsExpectedActRfProtocol for unknown, matching and mismatching.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, IsExpectedActRfProtocol001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();

    common.connectedProtocol_ = NFC_PROTOCOL_UNKNOWN;
    ASSERT_TRUE(ntf.IsExpectedActRfProtocol(NFA_PROTOCOL_T1T));

    common.connectedProtocol_ = NFA_PROTOCOL_T1T;
    ASSERT_TRUE(ntf.IsExpectedActRfProtocol(NFA_PROTOCOL_T1T));

    common.connectedProtocol_ = NFA_PROTOCOL_T1T;
    ASSERT_FALSE(ntf.IsExpectedActRfProtocol(NFA_PROTOCOL_T2T));
}

/**
 * @tc.name: SetDiscRstEvtNum001
 * @tc.desc: Test TagNciAdapterNtf SetDiscRstEvtNum only accepts values below the max.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, SetDiscRstEvtNum001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    ntf.SetDiscRstEvtNum(3);
    ASSERT_TRUE(ntf.GetDiscRstEvtNum() == 3);
    ntf.SetDiscRstEvtNum(static_cast<uint32_t>(MAX_NUM_TECHNOLOGY));
    ASSERT_TRUE(ntf.GetDiscRstEvtNum() == 3);
    ntf.SetDiscRstEvtNum(0);
}

/**
 * @tc.name: SetIsMultiTag001
 * @tc.desc: Test TagNciAdapterNtf SetIsMultiTag depends on multi-tag support.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, SetIsMultiTag001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();

    common.isMultiTagSupported_ = true;
    ntf.SetIsMultiTag(true);
    ASSERT_TRUE(ntf.GetIsMultiTag());
    ntf.SetIsMultiTag(false);
    ASSERT_FALSE(ntf.GetIsMultiTag());

    common.isMultiTagSupported_ = false;
    ntf.SetIsMultiTag(true);
    ASSERT_FALSE(ntf.GetIsMultiTag());
    common.isMultiTag_ = false;
}

/**
 * @tc.name: HandleReadComplete001
 * @tc.desc: Test TagNciAdapterNtf HandleReadComplete for idle, failed and successful reads.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, HandleReadComplete001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();

    common.isNdefReading_ = false;
    common.isNdefReadTimeOut_ = false;
    ntf.HandleReadComplete(NFA_STATUS_FAILED);
    ASSERT_FALSE(common.isNdefReadTimeOut_);

    common.isNdefReading_ = true;
    common.isNdefReadTimeOut_ = false;
    common.readNdefData_ = "abcd";
    ntf.HandleReadComplete(NFA_STATUS_FAILED);
    ASSERT_TRUE(common.isNdefReadTimeOut_);
    ASSERT_TRUE(common.readNdefData_ == "");

    common.isNdefReadTimeOut_ = false;
    ntf.HandleReadComplete(NFA_STATUS_OK);
    ASSERT_FALSE(common.isNdefReadTimeOut_);
    common.isNdefReading_ = false;
}

/**
 * @tc.name: HandleWriteFormatComplete001
 * @tc.desc: Test TagNciAdapterNtf write and format completion flags.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, HandleWriteFormatComplete001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();

    ntf.HandleWriteComplete(NFA_STATUS_OK);
    ASSERT_TRUE(common.isNdefWriteSuccess_);
    ntf.HandleWriteComplete(NFA_STATUS_FAILED);
    ASSERT_FALSE(common.isNdefWriteSuccess_);

    ntf.HandleFormatComplete(NFA_STATUS_OK);
    ASSERT_TRUE(common.isNdefFormatSuccess_);
    ntf.HandleFormatComplete(NFA_STATUS_FAILED);
    ASSERT_FALSE(common.isNdefFormatSuccess_);
}

/**
 * @tc.name: SetCurrRfStatus001
 * @tc.desc: Test TagNciAdapterNtf setters and getters for RF interface and protocol.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, SetCurrRfStatus001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();

    ntf.SetCurrRfInterface(0x1234);
    ASSERT_TRUE(common.connectedRfIface_ == 0x1234);
    ntf.SetCurrRfProtocol(NFA_PROTOCOL_T2T);
    ASSERT_TRUE(common.connectedProtocol_ == NFA_PROTOCOL_T2T);

    common.isReconnecting_ = true;
    ASSERT_TRUE(ntf.IsReconnecting());
    common.isReconnecting_ = false;
    ASSERT_FALSE(ntf.IsReconnecting());

    common.isSwitchingRfIface_ = true;
    ASSERT_TRUE(ntf.IsSwitchingRfIface());
    common.isSwitchingRfIface_ = false;
    ASSERT_FALSE(ntf.IsSwitchingRfIface());
}

/**
 * @tc.name: SetNfcID0ForTypeB001
 * @tc.desc: Test TagNciAdapterNtf SetNfcID0ForTypeB copies four bytes.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, SetNfcID0ForTypeB001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();
    uint8_t nfcId0[4] = {0x11, 0x22, 0x33, 0x44};
    ntf.SetNfcID0ForTypeB(nfcId0);
    ASSERT_TRUE(common.nfcID0_[0] == 0x11);
    ASSERT_TRUE(common.nfcID0_[3] == 0x44);
}

/**
 * @tc.name: TagStateDelegation001
 * @tc.desc: Test TagNciAdapterNtf tag state delegation to the RW adapter.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, TagStateDelegation001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    ntf.SetTagActivated();
    ASSERT_TRUE(TagNciAdapterRw::GetInstance().GetTagState() == TagNciAdapterRw::ACTIVE);
    ntf.SetTagDeactivated(false);
    ASSERT_TRUE(TagNciAdapterRw::GetInstance().GetTagState() == TagNciAdapterRw::IDLE);
}

/**
 * @tc.name: IsMultiMFCTagDelegation001
 * @tc.desc: Test TagNciAdapterNtf IsMultiMFCTag delegates to the RW adapter.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, IsMultiMFCTagDelegation001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();
    common.isMultiTag_ = true;
    common.connectedProtocol_ = NFC_PROTOCOL_MIFARE;
    ASSERT_TRUE(ntf.IsMultiMFCTag());
    common.isMultiTag_ = false;
}

/**
 * @tc.name: NdefCallbackTest001
 * @tc.desc: Test TagNciAdapterNtf NdefCallback register, data and unknown events.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, NdefCallbackTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();

    tNFA_NDEF_EVT_DATA regData {};
    regData.ndef_reg.status = NFA_STATUS_OK;
    regData.ndef_reg.ndef_type_handle = 0x1234;
    TagNciAdapterNtf::NdefCallback(NFA_NDEF_REGISTER_EVT, &regData);
    ASSERT_TRUE(ntf.ndefTypeHandle_ == 0x1234);

    uint8_t payload[2] = {0xAB, 0xCD};
    tNFA_NDEF_EVT_DATA dataEvt {};
    dataEvt.ndef_data.len = 2;
    dataEvt.ndef_data.p_data = payload;
    TagNciAdapterNtf::NdefCallback(NFA_NDEF_DATA_EVT, &dataEvt);
    ASSERT_TRUE(common.readNdefData_ == "ABCD");

    TagNciAdapterNtf::NdefCallback(0xFF, &dataEvt);
    ASSERT_TRUE(ntf.ndefTypeHandle_ == 0x1234);
    common.readNdefData_.clear();
}

/**
 * @tc.name: RegisterNdefHandlerTest001
 * @tc.desc: Test TagNciAdapterNtf RegisterNdefHandler for legacy and non legacy readers.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, RegisterNdefHandlerTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();

    common.isLegacyMifareReader_ = false;
    ntf.ndefTypeHandle_ = 0x55;
    ntf.RegisterNdefHandler();
    ASSERT_TRUE(ntf.ndefTypeHandle_ == NFA_HANDLE_INVALID);

    common.isLegacyMifareReader_ = true;
    ntf.ndefTypeHandle_ = 0x55;
    ntf.RegisterNdefHandler();
    ASSERT_TRUE(ntf.ndefTypeHandle_ == NFA_HANDLE_INVALID);
    common.isLegacyMifareReader_ = false;
}

/**
 * @tc.name: HandleSelectResultTest001
 * @tc.desc: Test TagNciAdapterNtf HandleSelectResult success and failure branches.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, HandleSelectResultTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();

    common.isLegacyMifareReader_ = false;
    common.isSwitchingRfIface_ = false;
    common.isReconnecting_ = false;
    ntf.HandleSelectResult(NFA_STATUS_OK);
    ASSERT_TRUE(common.isSwitchingRfIface_ == false);

    common.isSwitchingRfIface_ = true;
    common.isReconnecting_ = true;
    common.isReconnected_ = true;
    ntf.HandleSelectResult(NFA_STATUS_FAILED);
    ASSERT_TRUE(common.isReconnecting_ == false);
    ASSERT_TRUE(common.isReconnected_ == false);

    common.isSwitchingRfIface_ = false;
    common.isReconnecting_ = false;
    ntf.HandleSelectResult(NFA_STATUS_FAILED);
    ASSERT_TRUE(common.isReconnecting_ == false);
}

/**
 * @tc.name: SetConnectStatusTest001
 * @tc.desc: Test TagNciAdapterNtf SetConnectStatus extension and reconnect branches.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, SetConnectStatusTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();

    common.isLegacyMifareReader_ = true;
    common.isReconnecting_ = false;
    common.isReconnected_ = true;
    ntf.SetConnectStatus(false);
    ASSERT_TRUE(common.isReconnected_ == true);

    common.isLegacyMifareReader_ = false;
    common.isReconnecting_ = true;
    common.isReconnected_ = false;
    ntf.SetConnectStatus(true);
    ASSERT_TRUE(common.isReconnected_ == true);
    ASSERT_TRUE(common.isReconnecting_ == false);

    common.isReconnecting_ = true;
    common.isReconnected_ = true;
    ntf.SetConnectStatus(false);
    ASSERT_TRUE(common.isReconnected_ == false);
    ASSERT_TRUE(common.isReconnecting_ == false);
}

/**
 * @tc.name: SetDeactivatedStatusTest001
 * @tc.desc: Test TagNciAdapterNtf SetDeactivatedStatus for legacy and non legacy readers.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, SetDeactivatedStatusTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();

    common.isLegacyMifareReader_ = true;
    ntf.SetDeactivatedStatus();
    ASSERT_TRUE(common.isLegacyMifareReader_ == true);

    common.isLegacyMifareReader_ = false;
    ntf.SetDeactivatedStatus();
    ASSERT_TRUE(common.isLegacyMifareReader_ == false);
}

/**
 * @tc.name: HandleActivatedResultTest001
 * @tc.desc: Test TagNciAdapterNtf HandleActivatedResult early return and poll activation.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, HandleActivatedResultTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();

    common.isMultiTag_ = false;
    tNFA_CONN_EVT_DATA listenData {};
    listenData.activated.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_LISTEN_A;
    common.connectedProtocol_ = 0xAAAA;
    ntf.HandleActivatedResult(&listenData);
    ASSERT_TRUE(common.connectedProtocol_ == 0xAAAA);

    tNFA_CONN_EVT_DATA eeData {};
    eeData.activated.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_A;
    eeData.activated.activate_ntf.intf_param.type = NFC_INTERFACE_EE_DIRECT_RF;
    common.connectedProtocol_ = 0xBBBB;
    ntf.HandleActivatedResult(&eeData);
    ASSERT_TRUE(common.connectedProtocol_ == 0xBBBB);

    common.tagTechList_.clear();
    common.tagRfDiscIdList_.clear();
    common.tagRfProtocols_.clear();
    common.tagPollBytes_.clear();
    common.tagActivatedBytes_.clear();
    common.techListIndex_ = 0;
    common.multiTagTmpTechIdx_ = 0;
    common.discRstEvtNum_ = 1;
    tNFA_CONN_EVT_DATA pollData {};
    pollData.activated.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_A;
    pollData.activated.activate_ntf.protocol = NCI_PROTOCOL_T2T;
    pollData.activated.activate_ntf.rf_disc_id = 1;
    ntf.HandleActivatedResult(&pollData);
    ASSERT_TRUE(common.connectedProtocol_ == NCI_PROTOCOL_T2T);
    common.discRstEvtNum_ = 0;
}

/**
 * @tc.name: GetTechFromDataTest001
 * @tc.desc: Test TagNciAdapterNtf GetTechFromData for every supported protocol.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, GetTechFromDataTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();
    auto resetCommon = [&common]() {
        common.tagTechList_.clear();
        common.tagRfDiscIdList_.clear();
        common.tagRfProtocols_.clear();
        common.tagPollBytes_.clear();
        common.tagActivatedBytes_.clear();
        common.techListIndex_ = 0;
        common.multiTagTmpTechIdx_ = 0;
    };

    tNFA_ACTIVATED act {};
    act.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_A;
    act.activate_ntf.rf_disc_id = 1;

    resetCommon();
    act.activate_ntf.protocol = NCI_PROTOCOL_T1T;
    ntf.GetTechFromData(act);
    ASSERT_TRUE(common.tagTechList_.size() == 1);
    ASSERT_TRUE(common.tagTechList_[0] == TagNciAdapterCommon::TARGET_TYPE_ISO14443_3A);

    resetCommon();
    act.activate_ntf.protocol = NCI_PROTOCOL_T2T;
    act.activate_ntf.rf_tech_param.param.pa.nfcid1[0] = 0x04;
    act.activate_ntf.rf_tech_param.param.pa.sel_rsp = 0x00;
    ntf.GetTechFromData(act);
    ASSERT_TRUE(common.tagTechList_.size() == 2);
    ASSERT_TRUE(common.tagTechList_[1] == TagNciAdapterCommon::TARGET_TYPE_MIFARE_UL);

    resetCommon();
    act.activate_ntf.rf_tech_param.param.pa.nfcid1[0] = 0x00;
    ntf.GetTechFromData(act);
    ASSERT_TRUE(common.tagTechList_.size() == 1);

    resetCommon();
    act.activate_ntf.protocol = NCI_PROTOCOL_T3BT;
    ntf.GetTechFromData(act);
    ASSERT_TRUE(common.tagTechList_.size() == 1);
    ASSERT_TRUE(common.tagTechList_[0] == TagNciAdapterCommon::TARGET_TYPE_ISO14443_3B);

    resetCommon();
    act.activate_ntf.protocol = NCI_PROTOCOL_T3T;
    act.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_F;
    ntf.GetTechFromData(act);
    ASSERT_TRUE(common.tagTechList_.size() == 1);
    ASSERT_TRUE(common.tagTechList_[0] == TagNciAdapterCommon::TARGET_TYPE_FELICA);

    resetCommon();
    act.activate_ntf.protocol = NCI_PROTOCOL_ISO_DEP;
    act.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_A;
    act.activate_ntf.intf_param.type = NFC_INTERFACE_ISO_DEP;
    act.activate_ntf.intf_param.intf_param.pa_iso.fwi = 0;
    ntf.GetTechFromData(act);
    ASSERT_TRUE(common.tagTechList_.size() == 2);
    ASSERT_TRUE(common.tagTechList_[1] == TagNciAdapterCommon::TARGET_TYPE_ISO14443_3A);

    resetCommon();
    act.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_B;
    ntf.GetTechFromData(act);
    ASSERT_TRUE(common.tagTechList_.size() == 2);
    ASSERT_TRUE(common.tagTechList_[1] == TagNciAdapterCommon::TARGET_TYPE_ISO14443_3B);

    resetCommon();
    act.activate_ntf.protocol = NCI_PROTOCOL_15693;
    act.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_V;
    ntf.GetTechFromData(act);
    ASSERT_TRUE(common.tagTechList_.size() == 1);
    ASSERT_TRUE(common.tagTechList_[0] == TagNciAdapterCommon::TARGET_TYPE_V);

    resetCommon();
    act.activate_ntf.protocol = NFC_PROTOCOL_MIFARE;
    act.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_A;
    ntf.GetTechFromData(act);
    ASSERT_TRUE(common.tagTechList_.size() == 2);
    ASSERT_TRUE(common.tagTechList_[1] == TagNciAdapterCommon::TARGET_TYPE_MIFARE_CLASSIC);

    resetCommon();
    act.activate_ntf.protocol = static_cast<uint8_t>(0x7F);
    ntf.GetTechFromData(act);
    ASSERT_TRUE(common.tagTechList_.size() == 1);
    ASSERT_TRUE(common.tagTechList_[0] == TagNciAdapterCommon::TARGET_TYPE_UNKNOWN);

    resetCommon();
}

/**
 * @tc.name: GetUidFromDataTest001
 * @tc.desc: Test TagNciAdapterNtf GetUidFromData for A/B/F/V discovery types.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, GetUidFromDataTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();

    tNFA_ACTIVATED actA {};
    actA.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_A;
    actA.activate_ntf.rf_tech_param.param.pa.nfcid1_len = 2;
    actA.activate_ntf.rf_tech_param.param.pa.nfcid1[0] = 0x11;
    actA.activate_ntf.rf_tech_param.param.pa.nfcid1[1] = 0x22;
    ASSERT_TRUE(ntf.GetUidFromData(actA) == "1122");

    tNFA_ACTIVATED actB {};
    actB.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_B;
    actB.activate_ntf.protocol = NFA_PROTOCOL_T3BT;
    actB.activate_ntf.rf_tech_param.param.pb.pupiid[0] = 0xAA;
    ASSERT_TRUE(!ntf.GetUidFromData(actB).empty());

    tNFA_ACTIVATED actB2 {};
    actB2.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_B;
    actB2.activate_ntf.protocol = NCI_PROTOCOL_T2T;
    actB2.activate_ntf.rf_tech_param.param.pb.nfcid0[0] = 0xBB;
    ASSERT_TRUE(!ntf.GetUidFromData(actB2).empty());

    tNFA_ACTIVATED actF {};
    actF.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_F;
    actF.activate_ntf.rf_tech_param.param.pf.nfcid2[0] = 0xCC;
    ASSERT_TRUE(!ntf.GetUidFromData(actF).empty());

    tNFA_ACTIVATED actV {};
    actV.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_V;
    actV.params.i93.uid[0] = 0xDD;
    ASSERT_TRUE(!ntf.GetUidFromData(actV).empty());

    tNFA_ACTIVATED actX {};
    actX.activate_ntf.rf_tech_param.mode = 0xFF;
    ASSERT_TRUE(ntf.GetUidFromData(actX) == "");
}

/**
 * @tc.name: GetTechPollForTypeBTest001
 * @tc.desc: Test TagNciAdapterNtf GetTechPollForTypeB length and tech branches.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, GetTechPollForTypeBTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();

    tNFC_RF_TECH_PARAMS params {};
    params.param.pb.sensb_res_len = 10;
    params.param.pb.sensb_res[4] = 0x01;
    params.param.pb.sensb_res[5] = 0x02;
    ASSERT_TRUE(!ntf.GetTechPollForTypeB(params, TagNciAdapterCommon::TARGET_TYPE_ISO14443_3B).empty());

    params.param.pb.sensb_res_len = 2;
    ASSERT_TRUE(ntf.GetTechPollForTypeB(params, TagNciAdapterCommon::TARGET_TYPE_ISO14443_3B) == "");

    ASSERT_TRUE(ntf.GetTechPollForTypeB(params, TagNciAdapterCommon::TARGET_TYPE_ISO14443_3A) == "");
}

/**
 * @tc.name: GetTechPollFromDataTest001
 * @tc.desc: Test TagNciAdapterNtf GetTechPollFromData for all discovery types.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, GetTechPollFromDataTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();
    auto resetCommon = [&common]() {
        common.tagTechList_.clear();
        common.tagPollBytes_.clear();
        common.techListIndex_ = 0;
        common.multiTagTmpTechIdx_ = 0;
    };

    tNFA_ACTIVATED act {};
    act.activate_ntf.rf_tech_param.param.pa.sens_res[0] = 0x11;
    act.activate_ntf.rf_tech_param.param.pa.sens_res[1] = 0x22;

    resetCommon();
    act.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_A;
    common.techListIndex_ = 1;
    ntf.GetTechPollFromData(act);
    ASSERT_TRUE(common.tagPollBytes_.size() == 1);
    ASSERT_TRUE(common.tagPollBytes_[0] == "1122");

    resetCommon();
    act.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_B;
    act.activate_ntf.rf_tech_param.param.pb.sensb_res_len = 10;
    act.activate_ntf.rf_tech_param.param.pb.sensb_res[4] = 0x01;
    common.tagTechList_.push_back(TagNciAdapterCommon::TARGET_TYPE_ISO14443_3B);
    common.techListIndex_ = 1;
    ntf.GetTechPollFromData(act);
    ASSERT_TRUE(common.tagPollBytes_.size() == 1);
    ASSERT_TRUE(!common.tagPollBytes_[0].empty());

    resetCommon();
    act.activate_ntf.rf_tech_param.param.pb.sensb_res_len = 2;
    common.tagTechList_.push_back(TagNciAdapterCommon::TARGET_TYPE_ISO14443_3B);
    common.techListIndex_ = 1;
    ntf.GetTechPollFromData(act);
    ASSERT_TRUE(common.tagPollBytes_[0] == "");

    resetCommon();
    act.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_F;
    act.activate_ntf.rf_tech_param.param.pf.sensf_res[8] = 0x01;
    unsigned short sysCodes[1] = {0x1234};
    act.params.t3t.num_system_codes = 1;
    act.params.t3t.p_system_codes = sysCodes;
    common.techListIndex_ = 1;
    ntf.GetTechPollFromData(act);
    ASSERT_TRUE(common.tagPollBytes_.size() == 1);
    ASSERT_TRUE(!common.tagPollBytes_[0].empty());

    resetCommon();
    act.params.t3t.num_system_codes = 0;
    common.techListIndex_ = 1;
    ntf.GetTechPollFromData(act);
    ASSERT_TRUE(common.tagPollBytes_.size() == 1);

    resetCommon();
    act.activate_ntf.rf_tech_param.mode = NCI_DISCOVERY_TYPE_POLL_V;
    act.params.i93.afi = 0x01;
    act.params.i93.dsfid = 0x02;
    common.techListIndex_ = 1;
    ntf.GetTechPollFromData(act);
    ASSERT_TRUE(common.tagPollBytes_[0] == "0102");

    resetCommon();
    act.activate_ntf.rf_tech_param.mode = 0xFF;
    common.techListIndex_ = 1;
    ntf.GetTechPollFromData(act);
    ASSERT_TRUE(common.tagPollBytes_[0] == "");

    resetCommon();
}

/**
 * @tc.name: GetTechActForIsoDepTest001
 * @tc.desc: Test TagNciAdapterNtf GetTechActForIsoDep for A/B ISO-DEP and 3A techs.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, GetTechActForIsoDepTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();

    tNFA_ACTIVATED actA {};
    actA.activate_ntf.intf_param.type = NFC_INTERFACE_ISO_DEP;
    actA.activate_ntf.intf_param.intf_param.pa_iso.his_byte[0] = 0x01;
    actA.activate_ntf.intf_param.intf_param.pa_iso.his_byte_len = 1;
    tNFC_RF_TECH_PARAMS paramsA {};
    paramsA.mode = NCI_DISCOVERY_TYPE_POLL_A;
    ASSERT_TRUE(ntf.GetTechActForIsoDep(actA, paramsA, TagNciAdapterCommon::TARGET_TYPE_ISO14443_4) == "01");

    actA.activate_ntf.intf_param.intf_param.pa_iso.his_byte_len = 0;
    ASSERT_TRUE(ntf.GetTechActForIsoDep(actA, paramsA, TagNciAdapterCommon::TARGET_TYPE_ISO14443_4) == "");

    actA.activate_ntf.intf_param.type = NFC_INTERFACE_FRAME;
    ASSERT_TRUE(ntf.GetTechActForIsoDep(actA, paramsA, TagNciAdapterCommon::TARGET_TYPE_ISO14443_4) == "");

    tNFA_ACTIVATED actB {};
    actB.activate_ntf.intf_param.type = NFC_INTERFACE_ISO_DEP;
    actB.activate_ntf.intf_param.intf_param.pb_iso.hi_info[0] = 0x02;
    actB.activate_ntf.intf_param.intf_param.pb_iso.hi_info_len = 1;
    tNFC_RF_TECH_PARAMS paramsB {};
    paramsB.mode = NCI_DISCOVERY_TYPE_POLL_B;
    ASSERT_TRUE(ntf.GetTechActForIsoDep(actB, paramsB, TagNciAdapterCommon::TARGET_TYPE_ISO14443_4) == "02");

    actB.activate_ntf.intf_param.intf_param.pb_iso.hi_info_len = 0;
    ASSERT_TRUE(ntf.GetTechActForIsoDep(actB, paramsB, TagNciAdapterCommon::TARGET_TYPE_ISO14443_4) == "");

    tNFC_RF_TECH_PARAMS params3a {};
    params3a.mode = NCI_DISCOVERY_TYPE_POLL_A;
    params3a.param.pa.sel_rsp = 0x20;
    ASSERT_TRUE(ntf.GetTechActForIsoDep(actA, params3a, TagNciAdapterCommon::TARGET_TYPE_ISO14443_3A) == "20");

    ASSERT_TRUE(ntf.GetTechActForIsoDep(actA, params3a, TagNciAdapterCommon::TARGET_TYPE_FELICA) == "");
}

/**
 * @tc.name: GetTechActFromDataTest001
 * @tc.desc: Test TagNciAdapterNtf GetTechActFromData for every supported protocol.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, GetTechActFromDataTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();
    auto resetCommon = [&common]() {
        common.tagTechList_.clear();
        common.tagActivatedBytes_.clear();
        common.techListIndex_ = 0;
        common.multiTagTmpTechIdx_ = 0;
    };

    tNFA_ACTIVATED act {};
    act.activate_ntf.rf_tech_param.param.pa.sel_rsp = 0x08;

    resetCommon();
    act.activate_ntf.protocol = NCI_PROTOCOL_T1T;
    common.techListIndex_ = 1;
    ntf.GetTechActFromData(act);
    ASSERT_TRUE(common.tagActivatedBytes_[0] == "08");

    resetCommon();
    act.activate_ntf.protocol = NCI_PROTOCOL_T2T;
    common.techListIndex_ = 1;
    ntf.GetTechActFromData(act);
    ASSERT_TRUE(common.tagActivatedBytes_[0] == "08");

    resetCommon();
    act.activate_ntf.protocol = NCI_PROTOCOL_T3T;
    common.techListIndex_ = 1;
    ntf.GetTechActFromData(act);
    ASSERT_TRUE(common.tagActivatedBytes_[0] == "");

    resetCommon();
    act.activate_ntf.protocol = NCI_PROTOCOL_ISO_DEP;
    act.activate_ntf.intf_param.type = NFC_INTERFACE_ISO_DEP;
    act.activate_ntf.intf_param.intf_param.pa_iso.his_byte_len = 0;
    common.tagTechList_.push_back(TagNciAdapterCommon::TARGET_TYPE_ISO14443_4);
    common.techListIndex_ = 1;
    ntf.GetTechActFromData(act);
    ASSERT_TRUE(common.tagActivatedBytes_[0] == "");

    resetCommon();
    act.activate_ntf.protocol = NCI_PROTOCOL_15693;
    act.params.i93.afi = 0x01;
    act.params.i93.dsfid = 0x02;
    common.techListIndex_ = 1;
    ntf.GetTechActFromData(act);
    ASSERT_TRUE(common.tagActivatedBytes_[0] == "0102");

    resetCommon();
    act.activate_ntf.protocol = NFC_PROTOCOL_MIFARE;
    common.techListIndex_ = 1;
    ntf.GetTechActFromData(act);
    ASSERT_TRUE(common.tagActivatedBytes_[0] == "08");

    resetCommon();
    act.activate_ntf.protocol = static_cast<uint8_t>(0x7F);
    common.techListIndex_ = 1;
    ntf.GetTechActFromData(act);
    ASSERT_TRUE(common.tagActivatedBytes_[0] == "");

    resetCommon();
}

/**
 * @tc.name: ParseSpecTagTypeTest001
 * @tc.desc: Test TagNciAdapterNtf ParseSpecTagType for FelicaLite, MifareUL and DESFire.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, ParseSpecTagTypeTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();

    common.isFelicaLite_ = false;
    common.isMifareUltralight_ = false;
    common.isMifareDESFire_ = false;

    tNFA_ACTIVATED act {};
    act.activate_ntf.protocol = NFC_PROTOCOL_T3T;
    act.params.t3t.num_system_codes = 0;
    act.activate_ntf.rf_tech_param.mode = 0xFF;
    ntf.ParseSpecTagType(act);
    ASSERT_TRUE(common.isFelicaLite_ == false);

    tNFA_ACTIVATED ulAct {};
    ulAct.activate_ntf.rf_tech_param.mode = NFC_DISCOVERY_TYPE_POLL_A;
    ulAct.activate_ntf.rf_tech_param.param.pa.sens_res[0] = 0x44;
    ulAct.activate_ntf.rf_tech_param.param.pa.sens_res[1] = 0x00;
    ulAct.activate_ntf.rf_tech_param.param.pa.sel_rsp = 0x00;
    ulAct.activate_ntf.rf_tech_param.param.pa.nfcid1[0] = 0x04;
    ntf.ParseSpecTagType(ulAct);
    ASSERT_TRUE(common.isMifareUltralight_ == true);

    common.isMifareUltralight_ = false;
    ulAct.activate_ntf.rf_tech_param.param.pa.nfcid1[0] = 0x05;
    ntf.ParseSpecTagType(ulAct);
    ASSERT_TRUE(common.isMifareUltralight_ == false);

    common.isMifareUltralight_ = false;
    ulAct.activate_ntf.rf_tech_param.param.pa.nfcid1[0] = 0x04;
    ulAct.activate_ntf.rf_tech_param.param.pa.sens_res[1] = 0x03;
    ulAct.activate_ntf.rf_tech_param.param.pa.sel_rsp = 0x20;
    ntf.ParseSpecTagType(ulAct);
    ASSERT_TRUE(common.isMifareUltralight_ == false);
    ASSERT_TRUE(common.isMifareDESFire_ == true);

    common.isMifareDESFire_ = false;
    ulAct.activate_ntf.rf_tech_param.param.pa.sens_res[1] = 0x01;
    ntf.ParseSpecTagType(ulAct);
    ASSERT_TRUE(common.isMifareDESFire_ == false);

    common.isMifareDESFire_ = false;
    common.isFelicaLite_ = false;
    common.isMifareUltralight_ = false;
}

/**
 * @tc.name: GetT1tMaxMessageSizeTest001
 * @tc.desc: Test TagNciAdapterNtf GetT1tMaxMessageSize protocol and HR0 branches.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, GetT1tMaxMessageSizeTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();

    tNFA_ACTIVATED act {};
    act.activate_ntf.protocol = NCI_PROTOCOL_T2T;
    ASSERT_TRUE(ntf.GetT1tMaxMessageSize(act) == 0);

    act.activate_ntf.protocol = NFC_PROTOCOL_T1T;
    act.params.t1t.hr[0] = 0x11;
    ASSERT_TRUE(ntf.GetT1tMaxMessageSize(act) == 90);

    act.params.t1t.hr[0] = 0x12;
    ASSERT_TRUE(ntf.GetT1tMaxMessageSize(act) == 462);

    act.params.t1t.hr[0] = 0xFF;
    ASSERT_TRUE(ntf.GetT1tMaxMessageSize(act) == 0);
}

/**
 * @tc.name: GetRfInterfaceTest001
 * @tc.desc: Test TagNciAdapterNtf GetRfInterface protocol mapping.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, GetRfInterfaceTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();

    ASSERT_TRUE(ntf.GetRfInterface(NFA_PROTOCOL_ISO_DEP) == NFA_INTERFACE_ISO_DEP);
    ASSERT_TRUE(ntf.GetRfInterface(NFA_PROTOCOL_MIFARE) == NFA_INTERFACE_MIFARE);
    ASSERT_TRUE(ntf.GetRfInterface(NFA_PROTOCOL_T3T) == NFA_INTERFACE_FRAME);
}

/**
 * @tc.name: GetMultiTagTechsFromDataTest001
 * @tc.desc: Test TagNciAdapterNtf GetMultiTagTechsFromData invalid and valid index.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, GetMultiTagTechsFromDataTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();

    tNFA_DISC_RESULT data {};
    data.discovery_ntf.rf_disc_id = 3;
    data.discovery_ntf.protocol = NFA_PROTOCOL_T3T;

    common.multiTagDiscId_.clear();
    common.multiTagDiscProtocol_.clear();
    ntf.SetDiscRstEvtNum(0);
    uint32_t before = common.discNtfIndex_;
    ntf.GetMultiTagTechsFromData(data);
    ASSERT_TRUE(common.discNtfIndex_ == before);

    common.multiTagDiscId_.clear();
    common.multiTagDiscProtocol_.clear();
    common.multiTagDiscId_.push_back(0);
    common.multiTagDiscProtocol_.push_back(0);
    ntf.SetDiscRstEvtNum(0);
    common.discNtfIndex_ = 0;
    ntf.GetMultiTagTechsFromData(data);
    ASSERT_TRUE(common.multiTagDiscId_[0] == 3);
    ASSERT_TRUE(common.multiTagDiscProtocol_[0] == NFA_PROTOCOL_T3T);
    ASSERT_TRUE(common.discNtfIndex_ == 1);

    common.multiTagDiscId_.clear();
    common.multiTagDiscProtocol_.clear();
    ntf.SetDiscRstEvtNum(0);
}

/**
 * @tc.name: DoSelectForMultiTagTest001
 * @tc.desc: Test TagNciAdapterNtf DoSelectForMultiTag invalid index returns failed.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, DoSelectForMultiTagTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();

    ASSERT_TRUE(ntf.DoSelectForMultiTag(0xFF) == NFA_STATUS_FAILED);
}

/**
 * @tc.name: SkipProtoActivateIfNeedTest001
 * @tc.desc: Test TagNciAdapterNtf SkipProtoActivateIfNeed false branches.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, SkipProtoActivateIfNeedTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();

    ntf.g_multiTagParams.isSkipIsoDepAct = false;
    ASSERT_TRUE(ntf.SkipProtoActivateIfNeed(NFA_PROTOCOL_T3T) == false);
    ASSERT_TRUE(ntf.SkipProtoActivateIfNeed(NFA_PROTOCOL_ISO_DEP) == false);
    ntf.g_multiTagParams.isSkipIsoDepAct = false;
}

/**
 * @tc.name: SelectTheFirstTagTest001
 * @tc.desc: Test TagNciAdapterNtf SelectTheFirstTag no-selectable branches.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, SelectTheFirstTagTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();

    common.discNtfIndex_ = 0;
    ntf.isSkipMifareActive_ = false;
    ntf.SelectTheFirstTag();
    ASSERT_TRUE(ntf.g_selectedIdx == 0);

    common.multiTagDiscId_.clear();
    common.multiTagDiscProtocol_.clear();
    common.multiTagDiscId_.push_back(1);
    common.multiTagDiscProtocol_.push_back(NFA_PROTOCOL_MIFARE);
    common.discNtfIndex_ = 1;
    ntf.isSkipMifareActive_ = true;
    ntf.SelectTheFirstTag();
    ASSERT_TRUE(ntf.isSkipMifareActive_ == false);

    common.multiTagDiscProtocol_[0] = NFA_PROTOCOL_NFC_DEP;
    common.discNtfIndex_ = 1;
    ntf.isSkipMifareActive_ = false;
    ntf.SelectTheFirstTag();
    ASSERT_TRUE(ntf.isSkipMifareActive_ == false);

    common.multiTagDiscId_.clear();
    common.multiTagDiscProtocol_.clear();
    common.discNtfIndex_ = 0;
}

/**
 * @tc.name: SelectTheNextTagTest001
 * @tc.desc: Test TagNciAdapterNtf SelectTheNextTag empty and no-break branches.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, SelectTheNextTagTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();

    ntf.SetDiscRstEvtNum(0);
    ntf.SelectTheNextTag();
    ASSERT_TRUE(common.discRstEvtNum_ == 0);

    common.discNtfIndex_ = 0;
    ntf.SetDiscRstEvtNum(1);
    ntf.SelectTheNextTag();
    ASSERT_TRUE(common.discRstEvtNum_ == 0);

    common.multiTagDiscId_.clear();
    common.multiTagDiscProtocol_.clear();
    common.multiTagDiscId_.push_back(5);
    common.multiTagDiscProtocol_.push_back(NFA_PROTOCOL_T3T);
    common.discNtfIndex_ = 1;
    common.selectedTagIdx_ = 0;
    ntf.SetDiscRstEvtNum(1);
    ntf.SelectTheNextTag();
    ASSERT_TRUE(common.discRstEvtNum_ == 0);

    common.multiTagDiscId_.clear();
    common.multiTagDiscProtocol_.clear();
    common.discNtfIndex_ = 0;
}

/**
 * @tc.name: SetMultiTagDataTest001
 * @tc.desc: Test TagNciAdapterNtf SetMultiTagData key protocol branches.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, SetMultiTagDataTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();

    ntf.multiTagTimeDiff_.clear();
    ntf.multiTagTimeDiff_.push_back(100);
    ntf.multiTagTimeDiff_.push_back(300);
    common.multiTagDiscProtocol_.clear();
    common.multiTagDiscProtocol_.push_back(0);
    common.discRstEvtNum_ = 0;

    tNFC_RESULT_DEVT sak28 {};
    sak28.rf_tech_param.param.pa.sel_rsp = 0x13;
    ntf.SetMultiTagData(sak28);
    ASSERT_TRUE(common.multiTagDiscProtocol_[0] == NFC_PROTOCOL_ISO_DEP);

    common.multiTagDiscProtocol_[0] = 0;
    tNFC_RESULT_DEVT mfc {};
    mfc.rf_tech_param.param.pa.sel_rsp = 0x00;
    mfc.protocol = NFC_PROTOCOL_MIFARE;
    common.isMultiProtoMFC_ = true;
    common.isSkipNdefRead_ = false;
    ntf.SetMultiTagData(mfc);
    ASSERT_TRUE(common.isSkipNdefRead_ == true);

    common.isMultiProtoMFC_ = false;
    common.isSkipNdefRead_ = false;
    ntf.SetMultiTagData(mfc);
    ASSERT_TRUE(common.isSkipNdefRead_ == false);

    tNFC_RESULT_DEVT isoDep {};
    isoDep.rf_tech_param.param.pa.sel_rsp = 0x00;
    isoDep.protocol = NFC_PROTOCOL_ISO_DEP;
    common.isIsoDepDhReqFailed_ = true;
    ntf.g_multiTagParams.isSkipIsoDepAct = false;
    ntf.SetMultiTagData(isoDep);
    ASSERT_TRUE(ntf.g_multiTagParams.isSkipIsoDepAct == true);

    common.isIsoDepDhReqFailed_ = false;
    ntf.g_multiTagParams.isSkipIsoDepAct = false;
    ntf.SetMultiTagData(isoDep);
    ASSERT_TRUE(ntf.g_multiTagParams.isSkipIsoDepAct == false);

    common.tagRfProtocols_.clear();
    common.tagRfProtocols_.push_back(NFC_PROTOCOL_T3T);
    common.techListIndex_ = 1;
    tNFC_RESULT_DEVT other {};
    other.rf_tech_param.param.pa.sel_rsp = 0x00;
    other.protocol = NFC_PROTOCOL_T3T;
    other.more = NCI_DISCOVER_NTF_LAST;
    ntf.SetMultiTagData(other);
    ASSERT_TRUE(common.techListIndex_ == 1);

    common.tagRfProtocols_.clear();
    common.techListIndex_ = 0;
    common.isMultiProtoMFC_ = false;
    common.isIsoDepDhReqFailed_ = false;
    ntf.g_multiTagParams.isSkipIsoDepAct = false;
}

/**
 * @tc.name: IsMultiTagTest001
 * @tc.desc: Test TagNciAdapterNtf IsMultiTag uid count and compare branches.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, IsMultiTagTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();

    common.multiTagDiscId_.clear();
    common.multiTagDiscProtocol_.clear();
    common.multiTagDiscId_.push_back(1);
    common.multiTagDiscProtocol_.push_back(NFC_PROTOCOL_T3T);
    common.discNtfIndex_ = 1;

    for (uint32_t i = 0; i < sizeof(ntf.nfcID1_); i++) {
        ntf.nfcID1_[i] = 0x11;
    }
    uint8_t sameId[NCI_NFCID1_MAX_LEN] = {0};
    for (uint32_t i = 0; i < NCI_NFCID1_MAX_LEN; i++) {
        sameId[i] = 0x11;
    }
    tNFC_RESULT_DEVT devt {};
    devt.rf_disc_id = 2;
    common.isMultiTag_ = true;
    ntf.IsMultiTag(devt, sameId, NCI_NFCID1_MAX_LEN);
    ASSERT_TRUE(common.isMultiTag_ == false);

    uint8_t diffId[NCI_NFCID1_MAX_LEN] = {0};
    common.isMultiTag_ = true;
    ntf.IsMultiTag(devt, diffId, NCI_NFCID1_MAX_LEN);
    ASSERT_TRUE(common.isMultiTag_ == true);

    devt.rf_disc_id = 3;
    ntf.IsMultiTag(devt, diffId, NCI_NFCID1_MAX_LEN);
    ASSERT_TRUE(common.isMultiTag_ == true);

    devt.rf_disc_id = 1;
    ntf.IsMultiTag(devt, diffId, NCI_NFCID1_MAX_LEN);
    ASSERT_TRUE(common.isMultiTag_ == true);

    common.multiTagDiscId_.clear();
    common.multiTagDiscProtocol_.clear();
    common.discNtfIndex_ = 0;
    common.isMultiTag_ = false;
}

/**
 * @tc.name: HandleDiscResultTest001
 * @tc.desc: Test TagNciAdapterNtf HandleDiscResult invalid, single and multi uid branches.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, HandleDiscResultTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();

    common.tagRfProtocols_.clear();
    common.techListIndex_ = 0;

    common.discNtfIndex_ = 0;
    ntf.HandleDiscResult(nullptr);
    ASSERT_TRUE(common.discNtfIndex_ == 0);

    tNFA_CONN_EVT_DATA failData {};
    failData.disc_result.status = NFA_STATUS_FAILED;
    ntf.HandleDiscResult(&failData);
    ASSERT_TRUE(common.discNtfIndex_ == 0);

    common.multiTagDiscId_.clear();
    common.multiTagDiscProtocol_.clear();
    common.discNtfIndex_ = 0;
    tNFA_CONN_EVT_DATA firstData {};
    firstData.disc_result.status = NFA_STATUS_OK;
    firstData.disc_result.discovery_ntf.rf_disc_id = 1;
    firstData.disc_result.discovery_ntf.protocol = NFC_PROTOCOL_T3T;
    firstData.disc_result.discovery_ntf.more = NCI_DISCOVER_NTF_LAST;
    firstData.disc_result.discovery_ntf.rf_tech_param.mode = 0xFF;
    firstData.disc_result.discovery_ntf.rf_tech_param.param.pa.sel_rsp = 0x00;
    ntf.HandleDiscResult(&firstData);
    ASSERT_TRUE(common.discNtfIndex_ == 1);

    common.multiTagDiscId_.clear();
    common.multiTagDiscProtocol_.clear();
    common.discNtfIndex_ = 0;
    for (uint32_t i = 0; i < sizeof(ntf.nfcID1_); i++) {
        ntf.nfcID1_[i] = 0;
    }
    common.isMultiTag_ = true;
    tNFA_CONN_EVT_DATA sameData {};
    sameData.disc_result.status = NFA_STATUS_OK;
    sameData.disc_result.discovery_ntf.rf_disc_id = 2;
    sameData.disc_result.discovery_ntf.protocol = NFC_PROTOCOL_T3T;
    sameData.disc_result.discovery_ntf.more = NCI_DISCOVER_NTF_LAST;
    sameData.disc_result.discovery_ntf.rf_tech_param.mode = 0xFF;
    sameData.disc_result.discovery_ntf.rf_tech_param.param.pa.sel_rsp = 0x00;
    ntf.HandleDiscResult(&sameData);
    ASSERT_TRUE(common.isMultiTag_ == false);

    common.multiTagDiscId_.clear();
    common.multiTagDiscProtocol_.clear();
    common.discNtfIndex_ = 0;
    for (uint32_t i = 0; i < sizeof(ntf.nfcID1_); i++) {
        ntf.nfcID1_[i] = 0;
    }
    common.isMultiTag_ = true;
    tNFA_CONN_EVT_DATA diffData {};
    diffData.disc_result.status = NFA_STATUS_OK;
    diffData.disc_result.discovery_ntf.rf_disc_id = 2;
    diffData.disc_result.discovery_ntf.protocol = NFC_PROTOCOL_T3T;
    diffData.disc_result.discovery_ntf.more = NCI_DISCOVER_NTF_LAST;
    diffData.disc_result.discovery_ntf.rf_tech_param.mode = NFC_DISCOVERY_TYPE_POLL_A;
    diffData.disc_result.discovery_ntf.rf_tech_param.param.pa.nfcid1_len = NCI_NFCID1_MAX_LEN;
    for (uint32_t i = 0; i < NCI_NFCID1_MAX_LEN; i++) {
        diffData.disc_result.discovery_ntf.rf_tech_param.param.pa.nfcid1[i] = 0x22;
    }
    ntf.HandleDiscResult(&diffData);
    ASSERT_TRUE(common.isMultiTag_ == true);

    common.discNtfIndex_ = MAX_NUM_TECHNOLOGY;
    tNFA_CONN_EVT_DATA fullData {};
    fullData.disc_result.status = NFA_STATUS_OK;
    fullData.disc_result.discovery_ntf.rf_disc_id = 1;
    fullData.disc_result.discovery_ntf.more = NCI_DISCOVER_NTF_LAST;
    fullData.disc_result.discovery_ntf.rf_tech_param.mode = 0xFF;
    ntf.HandleDiscResult(&fullData);
    ASSERT_TRUE(common.discNtfIndex_ == MAX_NUM_TECHNOLOGY);

    common.multiTagDiscId_.clear();
    common.multiTagDiscProtocol_.clear();
    common.discNtfIndex_ = 0;
    tNFA_CONN_EVT_DATA moreData {};
    moreData.disc_result.status = NFA_STATUS_OK;
    moreData.disc_result.discovery_ntf.rf_disc_id = 1;
    moreData.disc_result.discovery_ntf.protocol = NFC_PROTOCOL_T3T;
    moreData.disc_result.discovery_ntf.more = NCI_DISCOVER_NTF_MORE;
    moreData.disc_result.discovery_ntf.rf_tech_param.mode = 0xFF;
    moreData.disc_result.discovery_ntf.rf_tech_param.param.pa.sel_rsp = 0x00;
    ntf.HandleDiscResult(&moreData);
    ASSERT_TRUE(common.discNtfIndex_ == 1);

    common.multiTagDiscId_.clear();
    common.multiTagDiscProtocol_.clear();
    common.discNtfIndex_ = 0;
    common.isMultiTag_ = false;
}

/**
 * @tc.name: BuildTagInfoTest001
 * @tc.desc: Test TagNciAdapterNtf BuildTagInfo multi tag path updates temp tech index.
 * @tc.type: FUNC
 */
HWTEST_F(TagNciAdapterNtfTest, BuildTagInfoTest001, TestSize.Level1)
{
    TagNciAdapterNtf &ntf = TagNciAdapterNtf::GetInstance();
    TagNciAdapterCommon &common = TagNciAdapterCommon::GetInstance();

    common.tagTechList_.clear();
    common.tagRfDiscIdList_.clear();
    common.tagRfProtocols_.clear();
    common.tagPollBytes_.clear();
    common.tagActivatedBytes_.clear();
    common.techListIndex_ = 0;
    common.multiTagTmpTechIdx_ = 0;
    common.discRstEvtNum_ = 1;

    tNFA_ACTIVATED act {};
    act.activate_ntf.protocol = NFC_PROTOCOL_T3T;
    act.activate_ntf.rf_tech_param.mode = 0xFF;
    act.params.t3t.num_system_codes = 0;
    ntf.BuildTagInfo(act);
    ASSERT_TRUE(common.discRstEvtNum_ == 1);
    ASSERT_TRUE(common.multiTagTmpTechIdx_ == 0);
    ASSERT_TRUE(common.techListIndex_ == 0);

    common.discRstEvtNum_ = 0;
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
