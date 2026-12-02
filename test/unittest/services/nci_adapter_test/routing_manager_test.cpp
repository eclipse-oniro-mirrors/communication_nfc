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
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "nfc_sdk_common.h"
#include "nfcc_nci_adapter.h"
#define private public
#include "routing_manager.h"
#undef private

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC::NCI;

namespace {
constexpr tNFA_HANDLE ROUTE_HANDLE_HOST = 0x400;
constexpr tNFA_HANDLE ROUTE_HANDLE_ESE = 0x4C0;
constexpr tNFA_HANDLE ROUTE_HANDLE_UICC1 = 0x480;
constexpr tNFA_HANDLE ROUTE_HANDLE_UICC2 = 0x481;
constexpr uint32_t PROTO_ROUTE_POWER_ESE = 0x013B;
constexpr uint32_t PROTO_ROUTE_POWER_SIM1 = 0x023B;
} // namespace

class RoutingManagerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void RoutingManagerTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase RoutingManagerTest." << std::endl;
}

void RoutingManagerTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase RoutingManagerTest." << std::endl;
}

void RoutingManagerTest::SetUp()
{
    std::cout << " SetUp RoutingManagerTest." << std::endl;
}

void RoutingManagerTest::TearDown()
{
    std::cout << " TearDown RoutingManagerTest." << std::endl;
}

/**
 * @tc.name: GetEeHandle001
 * @tc.desc: Test RoutingManager GetEeHandle maps every route destination and default.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, GetEeHandle001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    ASSERT_TRUE(rm.GetEeHandle(0x00) == ROUTE_HANDLE_HOST);
    ASSERT_TRUE(rm.GetEeHandle(0x01) == ROUTE_HANDLE_ESE);
    ASSERT_TRUE(rm.GetEeHandle(0x02) == ROUTE_HANDLE_UICC1);
    ASSERT_TRUE(rm.GetEeHandle(0x03) == ROUTE_HANDLE_UICC2);
    ASSERT_TRUE(rm.GetEeHandle(0x09) == ROUTE_HANDLE_HOST);
}

/**
 * @tc.name: GetDefaultProtoRouteAndPower001
 * @tc.desc: Test RoutingManager GetDefaultProtoRouteAndPower for ESE and SIM.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, GetDefaultProtoRouteAndPower001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    ASSERT_TRUE(rm.GetDefaultProtoRouteAndPower(
        static_cast<int>(KITS::DefaultPaymentType::TYPE_ESE)) == PROTO_ROUTE_POWER_ESE);
    ASSERT_TRUE(rm.GetDefaultProtoRouteAndPower(0) == PROTO_ROUTE_POWER_SIM1);
}

/**
 * @tc.name: GetProtoMaskFromTechMask001
 * @tc.desc: Test RoutingManager GetProtoMaskFromTechMask for all technologies and empty.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, GetProtoMaskFromTechMask001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();

    uint32_t techA = NFA_TECHNOLOGY_MASK_A;
    ASSERT_TRUE(rm.GetProtoMaskFromTechMask(techA) == NFA_PROTOCOL_MASK_ISO_DEP);
    ASSERT_TRUE((techA & NFA_TECHNOLOGY_MASK_A) == 0);

    uint32_t techB = NFA_TECHNOLOGY_MASK_B;
    ASSERT_TRUE(rm.GetProtoMaskFromTechMask(techB) == NFA_PROTOCOL_MASK_NFC_DEP);

    uint32_t techF = NFA_TECHNOLOGY_MASK_F;
    ASSERT_TRUE(rm.GetProtoMaskFromTechMask(techF) == NFA_PROTOCOL_MASK_T3T);

    uint32_t techV = NFA_TECHNOLOGY_MASK_V;
    ASSERT_TRUE(rm.GetProtoMaskFromTechMask(techV) == NFC_PROTOCOL_MASK_ISO7816);

    uint32_t mixed = NFA_TECHNOLOGY_MASK_A | NFA_TECHNOLOGY_MASK_B;
    ASSERT_TRUE(rm.GetProtoMaskFromTechMask(mixed) == NFA_PROTOCOL_MASK_ISO_DEP);
    ASSERT_TRUE((mixed & NFA_TECHNOLOGY_MASK_A) == 0);
    ASSERT_TRUE((mixed & NFA_TECHNOLOGY_MASK_B) != 0);

    uint32_t none = 0;
    ASSERT_TRUE(rm.GetProtoMaskFromTechMask(none) == 0);
}

/**
 * @tc.name: ComputeRoutingParams001
 * @tc.desc: Test RoutingManager ComputeRoutingParams completes for type ESE and SIM.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, ComputeRoutingParams001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    ASSERT_TRUE(rm.ComputeRoutingParams(static_cast<int>(KITS::DefaultPaymentType::TYPE_ESE)));
    ASSERT_TRUE(rm.ComputeRoutingParams(0));
}

/**
 * @tc.name: AddAidRouting001
 * @tc.desc: Test RoutingManager AddAidRouting fails when the NFA stack is not started.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, AddAidRouting001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    ASSERT_FALSE(rm.AddAidRouting("A000000001", ROUTE_HANDLE_ESE, 0, 0x3B));
}

/**
 * @tc.name: ClearAidTable001
 * @tc.desc: Test RoutingManager ClearAidTable fails when the NFA stack is not started.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, ClearAidTable001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    ASSERT_FALSE(rm.ClearAidTable());
}
namespace {
class TestCeHostListener : public INciCeInterface::ICeHostListener {
public:
    void FieldActivated() override {}
    void FieldDeactivated() override {}
    void OnCardEmulationData(const std::vector<uint8_t> &data) override
    {
        lastData = data;
        dataCount++;
    }
    void OnCardEmulationActivated() override
    {
        activated = true;
    }
    void OnCardEmulationDeactivated() override
    {
        deactivated = true;
    }

    std::vector<uint8_t> lastData;
    int dataCount = 0;
    bool activated = false;
    bool deactivated = false;
};
} // namespace

/**
 * @tc.name: SetRoutingEntry001
 * @tc.desc: Test RoutingManager SetRoutingEntry fails when NFA stack is not started.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, SetRoutingEntry001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    ASSERT_TRUE(rm.SetRoutingEntry(0x01, 0x03, 0x00, 0x3B) == NFA_STATUS_FAILED);
    ASSERT_TRUE(rm.SetRoutingEntry(0x02, 0x01, 0x00, 0x3B) == NFA_STATUS_FAILED);
    ASSERT_TRUE(rm.SetRoutingEntry(0x02, 0x10, 0x01, 0x3B) == NFA_STATUS_FAILED);
    uint8_t savedMask = rm.hostListenTechMask_;
    rm.hostListenTechMask_ = 0;
    ASSERT_TRUE(rm.SetRoutingEntry(0x01, 0x03, 0x01, 0x3B) == NFA_STATUS_FAILED);
    rm.hostListenTechMask_ = savedMask;
}

/**
 * @tc.name: RegisterRoutingEntry001
 * @tc.desc: Test RoutingManager register proto/tech routing entry keeps secure flag.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, RegisterRoutingEntry001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    rm.isSecureNfcEnabled_ = true;
    rm.RegisterProtoRoutingEntry(ROUTE_HANDLE_ESE, 1, 1, 1, 1, 1, 1);
    rm.RegisterTechRoutingEntry(ROUTE_HANDLE_ESE, 1, 1, 1, 1, 1, 1);
    ASSERT_TRUE(rm.isSecureNfcEnabled_);
    rm.isSecureNfcEnabled_ = false;
    rm.RegisterProtoRoutingEntry(ROUTE_HANDLE_ESE, 1, 1, 1, 1, 1, 1);
    rm.RegisterTechRoutingEntry(ROUTE_HANDLE_ESE, 1, 1, 1, 1, 1, 1);
    ASSERT_FALSE(rm.isSecureNfcEnabled_);
}

/**
 * @tc.name: ClearRoutingEntry001
 * @tc.desc: Test RoutingManager ClearRoutingEntry returns false when NFA is not started.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, ClearRoutingEntry001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    ASSERT_FALSE(rm.ClearRoutingEntry(0x00));
    ASSERT_FALSE(rm.ClearRoutingEntry(0x01));
    ASSERT_FALSE(rm.ClearRoutingEntry(0x02));
    ASSERT_FALSE(rm.ClearRoutingEntry(0x03));
}

/**
 * @tc.name: UpdateDefaultProtoRoute001
 * @tc.desc: Test RoutingManager UpdateDefaultProtoRoute keeps routing state.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, UpdateDefaultProtoRoute001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    uint32_t savedRoute = rm.defaultIsoDepRoute_;
    bool savedSecure = rm.isSecureNfcEnabled_;
    rm.defaultIsoDepRoute_ = NFC_DH_ID;
    rm.isSecureNfcEnabled_ = false;
    rm.UpdateDefaultProtoRoute();
    ASSERT_TRUE(rm.defaultIsoDepRoute_ == NFC_DH_ID);
    rm.defaultIsoDepRoute_ = 0x01 | NFA_HANDLE_GROUP_EE;
    rm.isSecureNfcEnabled_ = true;
    rm.UpdateDefaultProtoRoute();
    ASSERT_TRUE(rm.isSecureNfcEnabled_);
    rm.defaultIsoDepRoute_ = savedRoute;
    rm.isSecureNfcEnabled_ = savedSecure;
}

/**
 * @tc.name: SetOffHostNfceeTechMask001
 * @tc.desc: Test RoutingManager SetOffHostNfceeTechMask does not alter default route.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, SetOffHostNfceeTechMask001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    uint32_t savedRoute = rm.defaultOffHostRoute_;
    rm.SetOffHostNfceeTechMask();
    ASSERT_TRUE(rm.defaultOffHostRoute_ == savedRoute);
}

/**
 * @tc.name: IsTypeABSupportedInEe001
 * @tc.desc: Test RoutingManager IsTypeABSupportedInEe returns false without EE info.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, IsTypeABSupportedInEe001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    ASSERT_FALSE(rm.IsTypeABSupportedInEe(ROUTE_HANDLE_ESE));
    ASSERT_FALSE(rm.IsTypeABSupportedInEe(NFA_HANDLE_GROUP_EE | 0x01));
}

/**
 * @tc.name: UpdateDefaultRoute001
 * @tc.desc: Test RoutingManager UpdateDefaultRoute keeps system code default.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, UpdateDefaultRoute001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    int savedSysCode = rm.defaultSysCode_;
    rm.UpdateDefaultRoute();
    ASSERT_TRUE(rm.defaultSysCode_ == savedSysCode);
}

/**
 * @tc.name: OnNfcDeinit001
 * @tc.desc: Test RoutingManager OnNfcDeinit early return and deinit flag setting.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, OnNfcDeinit001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    uint32_t savedOffHost = rm.defaultOffHostRoute_;
    uint32_t savedFelica = rm.defaultFelicaRoute_;
    bool savedDeinit = rm.isDeinitializing_;
    rm.defaultOffHostRoute_ = 0;
    rm.defaultFelicaRoute_ = 0;
    rm.isDeinitializing_ = false;
    rm.OnNfcDeinit();
    ASSERT_FALSE(rm.isDeinitializing_);
    rm.defaultOffHostRoute_ = 0x01;
    rm.defaultFelicaRoute_ = 0x02;
    rm.isDeinitializing_ = false;
    rm.OnNfcDeinit();
    ASSERT_TRUE(rm.isDeinitializing_);
    rm.defaultOffHostRoute_ = savedOffHost;
    rm.defaultFelicaRoute_ = savedFelica;
    rm.isDeinitializing_ = savedDeinit;
}

/**
 * @tc.name: ClearAllEventsAndDeinitialize001
 * @tc.desc: Test RoutingManager ClearAllEvents and Deinitialize.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, ClearAllEventsAndDeinitialize001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    bool savedSecure = rm.isSecureNfcEnabled_;
    rm.ClearAllEvents();
    ASSERT_TRUE(rm.isSecureNfcEnabled_ == savedSecure);
    uint32_t savedOffHost = rm.defaultOffHostRoute_;
    uint32_t savedFelica = rm.defaultFelicaRoute_;
    bool savedDeinit = rm.isDeinitializing_;
    rm.defaultOffHostRoute_ = 0x01;
    rm.defaultFelicaRoute_ = 0x02;
    rm.isDeinitializing_ = false;
    rm.Deinitialize();
    ASSERT_TRUE(rm.isDeinitializing_);
    rm.defaultOffHostRoute_ = savedOffHost;
    rm.defaultFelicaRoute_ = savedFelica;
    rm.isDeinitializing_ = savedDeinit;
}

/**
 * @tc.name: UpdateEeTechRouteSetting001
 * @tc.desc: Test RoutingManager UpdateEeTechRouteSetting builds technology masks.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, UpdateEeTechRouteSetting001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    tNFA_EE_DISCOVER_REQ savedInfo = rm.eeInfo_;
    uint32_t savedOffHost = rm.defaultOffHostRoute_;
    uint32_t savedFelica = rm.defaultFelicaRoute_;
    bool savedSecure = rm.isSecureNfcEnabled_;

    rm.eeInfo_.num_ee = 0;
    ASSERT_TRUE(rm.UpdateEeTechRouteSetting() == 0);

    rm.defaultOffHostRoute_ = 0x01;
    rm.defaultFelicaRoute_ = 0x02;
    rm.isSecureNfcEnabled_ = false;
    rm.eeInfo_.num_ee = 2;
    rm.eeInfo_.ee_disc_info[0].ee_handle = 0x01 | NFA_HANDLE_GROUP_EE;
    rm.eeInfo_.ee_disc_info[0].la_protocol = 1;
    rm.eeInfo_.ee_disc_info[0].lb_protocol = 1;
    rm.eeInfo_.ee_disc_info[0].lf_protocol = 0;
    rm.eeInfo_.ee_disc_info[1].ee_handle = 0x02 | NFA_HANDLE_GROUP_EE;
    rm.eeInfo_.ee_disc_info[1].la_protocol = 0;
    rm.eeInfo_.ee_disc_info[1].lb_protocol = 0;
    rm.eeInfo_.ee_disc_info[1].lf_protocol = 1;
    tNFA_TECHNOLOGY_MASK mask = rm.UpdateEeTechRouteSetting();
    ASSERT_TRUE((mask & NFA_TECHNOLOGY_MASK_A) != 0);
    ASSERT_TRUE((mask & NFA_TECHNOLOGY_MASK_B) != 0);
    ASSERT_TRUE((mask & NFA_TECHNOLOGY_MASK_F) != 0);

    rm.eeInfo_ = savedInfo;
    rm.defaultOffHostRoute_ = savedOffHost;
    rm.defaultFelicaRoute_ = savedFelica;
    rm.isSecureNfcEnabled_ = savedSecure;
}

/**
 * @tc.name: SetDefaultAidRoute001
 * @tc.desc: Test RoutingManager SetDefaultAidRoute keeps secure nfc flag.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, SetDefaultAidRoute001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    bool savedSecure = rm.isSecureNfcEnabled_;
    rm.isSecureNfcEnabled_ = false;
    rm.SetDefaultAidRoute(static_cast<int>(KITS::DefaultPaymentType::TYPE_ESE));
    ASSERT_FALSE(rm.isSecureNfcEnabled_);
    rm.isSecureNfcEnabled_ = true;
    rm.SetDefaultAidRoute(0);
    ASSERT_TRUE(rm.isSecureNfcEnabled_);
    rm.isSecureNfcEnabled_ = savedSecure;
}

/**
 * @tc.name: CommitRouting001
 * @tc.desc: Test RoutingManager CommitRouting resets ee info changed flag.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, CommitRouting001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    tNFA_EE_DISCOVER_REQ savedInfo = rm.eeInfo_;
    bool savedChanged = rm.isEeInfoChanged_;
    rm.eeInfo_.num_ee = 0;
    rm.isEeInfoChanged_ = true;
    rm.CommitRouting();
    ASSERT_FALSE(rm.isEeInfoChanged_);
    rm.eeInfo_ = savedInfo;
    rm.isEeInfoChanged_ = savedChanged;
}

/**
 * @tc.name: Initialize001
 * @tc.desc: Test RoutingManager Initialize fails when NFA EE register is unavailable.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, Initialize001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    rm.mRxDataBuffer.push_back(0x01);
    ASSERT_FALSE(rm.Initialize());
    ASSERT_TRUE(rm.mRxDataBuffer.empty());
}

/**
 * @tc.name: DoNfaEeAddOrRemoveAidEvent001
 * @tc.desc: Test RoutingManager DoNfaEeAddOrRemoveAidEvent updates aid configured flag.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, DoNfaEeAddOrRemoveAidEvent001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    tNFA_EE_CBACK_DATA data{};
    data.status = NFA_STATUS_OK;
    rm.DoNfaEeAddOrRemoveAidEvent(&data);
    ASSERT_TRUE(rm.isAidRoutingConfigured_);
    data.status = NFA_STATUS_FAILED;
    rm.DoNfaEeAddOrRemoveAidEvent(&data);
    ASSERT_FALSE(rm.isAidRoutingConfigured_);
}

/**
 * @tc.name: DoNfaEeDeregisterEvent001
 * @tc.desc: Test RoutingManager DoNfaEeDeregisterEvent clears ee info and deinit flags.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, DoNfaEeDeregisterEvent001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    tNFA_EE_CBACK_DATA data{};
    rm.isEeInfoReceived_ = true;
    rm.isDeinitializing_ = true;
    rm.DoNfaEeDeregisterEvent(&data);
    ASSERT_FALSE(rm.isEeInfoReceived_);
    ASSERT_FALSE(rm.isDeinitializing_);
}

/**
 * @tc.name: DoNfaEeDiscoverReqEvent001
 * @tc.desc: Test RoutingManager DoNfaEeDiscoverReqEvent ee info state transitions.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, DoNfaEeDiscoverReqEvent001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    tNFA_EE_CBACK_DATA data{};
    data.discover_req.num_ee = 0;
    rm.isEeInfoReceived_ = false;
    rm.isDeinitializing_ = false;
    rm.isEeInfoChanged_ = false;
    rm.DoNfaEeDiscoverReqEvent(&data);
    ASSERT_TRUE(rm.isEeInfoReceived_);
    ASSERT_FALSE(rm.isEeInfoChanged_);
    rm.isEeInfoReceived_ = true;
    rm.isDeinitializing_ = false;
    rm.isEeInfoChanged_ = false;
    rm.DoNfaEeDiscoverReqEvent(&data);
    ASSERT_TRUE(rm.isEeInfoChanged_);
    rm.isEeInfoReceived_ = true;
    rm.isDeinitializing_ = true;
    rm.isEeInfoChanged_ = false;
    rm.DoNfaEeDiscoverReqEvent(&data);
    ASSERT_FALSE(rm.isEeInfoChanged_);
}

/**
 * @tc.name: EventNotifiers001
 * @tc.desc: Test RoutingManager EE event notifiers do not mutate deinit state.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, EventNotifiers001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    tNFA_EE_CBACK_DATA data{};
    data.mode_set.status = NFA_STATUS_OK;
    data.mode_set.ee_handle = ROUTE_HANDLE_ESE;
    bool savedDeinit = rm.isDeinitializing_;
    rm.DoNfaEeModeSetEvent(&data);
    rm.DoNfaEeRegisterEvent();
    rm.DoNfaEeUpdateEvent();
    rm.NotifyRoutingEvent();
    rm.DoNfaEeRegisterEvt();
    ASSERT_TRUE(rm.isDeinitializing_ == savedDeinit);
}

/**
 * @tc.name: NfaEeCallback001
 * @tc.desc: Test RoutingManager NfaEeCallback dispatches EE events.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, NfaEeCallback001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    tNFA_EE_CBACK_DATA data{};

    rm.isAidRoutingConfigured_ = false;
    RoutingManager::NfaEeCallback(NFA_EE_ADD_AID_EVT, nullptr);
    ASSERT_FALSE(rm.isAidRoutingConfigured_);

    data.status = NFA_STATUS_OK;
    RoutingManager::NfaEeCallback(NFA_EE_ADD_AID_EVT, &data);
    ASSERT_TRUE(rm.isAidRoutingConfigured_);
    data.status = NFA_STATUS_FAILED;
    RoutingManager::NfaEeCallback(NFA_EE_REMOVE_AID_EVT, &data);
    ASSERT_FALSE(rm.isAidRoutingConfigured_);

    rm.isEeInfoReceived_ = true;
    rm.isDeinitializing_ = true;
    RoutingManager::NfaEeCallback(NFA_EE_DEREGISTER_EVT, &data);
    ASSERT_FALSE(rm.isEeInfoReceived_);
    ASSERT_FALSE(rm.isDeinitializing_);

    data.discover_req.num_ee = 0;
    rm.isEeInfoReceived_ = false;
    rm.isDeinitializing_ = false;
    rm.isEeInfoChanged_ = false;
    RoutingManager::NfaEeCallback(NFA_EE_DISCOVER_REQ_EVT, &data);
    ASSERT_TRUE(rm.isEeInfoReceived_);
    ASSERT_FALSE(rm.isEeInfoChanged_);

    tNFA_EE_EVT events[] = {
        NFA_EE_REGISTER_EVT, NFA_EE_MODE_SET_EVT, NFA_EE_SET_TECH_CFG_EVT, NFA_EE_CLEAR_TECH_CFG_EVT,
        NFA_EE_SET_PROTO_CFG_EVT, NFA_EE_CLEAR_PROTO_CFG_EVT, NFA_EE_ACTION_EVT, NFA_EE_NO_CB_ERR_EVT,
        NFA_EE_ADD_SYSCODE_EVT, NFA_EE_REMOVE_SYSCODE_EVT, NFA_EE_NEW_EE_EVT, NFA_EE_UPDATED_EVT,
        NFA_EE_PWR_AND_LINK_CTRL_EVT, static_cast<tNFA_EE_EVT>(0xFF)
    };
    for (auto event : events) {
        RoutingManager::NfaEeCallback(event, &data);
    }
    ASSERT_TRUE(rm.mRxDataBuffer.empty());
}

/**
 * @tc.name: DoNfaCeDataEvt001
 * @tc.desc: Test RoutingManager DoNfaCeDataEvt buffers and flushes CE data.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, DoNfaCeDataEvt001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    std::shared_ptr<TestCeHostListener> listener = std::make_shared<TestCeHostListener>();
    NfccNciAdapter::GetInstance().SetCeHostListener(listener);
    rm.mRxDataBuffer.clear();

    uint8_t raw[] = {0x01, 0x02, 0x03};
    tNFA_CE_DATA ceData{};
    ceData.status = NFC_STATUS_CONTINUE;
    ceData.len = 2;
    ceData.p_data = raw;
    rm.DoNfaCeDataEvt(ceData);
    ASSERT_TRUE(rm.mRxDataBuffer.size() == 2);
    ASSERT_TRUE(listener->dataCount == 0);

    ceData.status = NFA_STATUS_OK;
    ceData.len = 1;
    ceData.p_data = &raw[2];
    rm.DoNfaCeDataEvt(ceData);
    ASSERT_TRUE(rm.mRxDataBuffer.empty());
    ASSERT_TRUE(listener->dataCount == 1);
    ASSERT_TRUE(listener->lastData.size() == 3);

    ceData.status = NFA_STATUS_FAILED;
    ceData.len = 2;
    ceData.p_data = raw;
    rm.DoNfaCeDataEvt(ceData);
    ASSERT_TRUE(listener->dataCount == 2);
    ASSERT_TRUE(listener->lastData.empty());

    NfccNciAdapter::GetInstance().SetCeHostListener(std::weak_ptr<INciCeInterface::ICeHostListener>());
}

/**
 * @tc.name: NfaCeStackCallback001
 * @tc.desc: Test RoutingManager NfaCeStackCallback dispatches CE events.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, NfaCeStackCallback001, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    std::shared_ptr<TestCeHostListener> listener = std::make_shared<TestCeHostListener>();
    NfccNciAdapter::GetInstance().SetCeHostListener(listener);
    rm.mRxDataBuffer.clear();

    RoutingManager::NfaCeStackCallback(NFA_CE_DATA_EVT, nullptr);
    ASSERT_TRUE(listener->dataCount == 0);

    uint8_t raw[] = {0x0A, 0x0B};
    tNFA_CONN_EVT_DATA evt{};
    evt.ce_data.status = NFA_STATUS_OK;
    evt.ce_data.len = 2;
    evt.ce_data.p_data = raw;
    RoutingManager::NfaCeStackCallback(NFA_CE_DATA_EVT, &evt);
    ASSERT_TRUE(listener->dataCount == 1);
    ASSERT_TRUE(listener->lastData.size() == 2);

    RoutingManager::NfaCeStackCallback(NFA_EE_REGISTER_EVT, &evt);
    RoutingManager::NfaCeStackCallback(NFA_CE_ACTIVATED_EVT, &evt);
    ASSERT_TRUE(listener->activated);
    RoutingManager::NfaCeStackCallback(NFA_DEACTIVATED_EVT, &evt);
    ASSERT_TRUE(listener->deactivated);
    RoutingManager::NfaCeStackCallback(NFA_CE_DEACTIVATED_EVT, &evt);
    ASSERT_TRUE(listener->deactivated);
    RoutingManager::NfaCeStackCallback(0xFF, &evt);
    ASSERT_TRUE(listener->dataCount == 1);

    NfccNciAdapter::GetInstance().SetCeHostListener(std::weak_ptr<INciCeInterface::ICeHostListener>());
}

/**
 * @tc.name: SetRoutingEntry002
 * @tc.desc: Test SetRoutingEntry skips routing branches for unknown type and power masks.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, SetRoutingEntry002, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    ASSERT_TRUE(rm.SetRoutingEntry(0x01, 0x03, 0x01, 0x3B) == NFA_STATUS_FAILED);
    ASSERT_TRUE(rm.SetRoutingEntry(0x01, 0x01, 0x01, 0x04) == NFA_STATUS_FAILED);
    ASSERT_TRUE(rm.SetRoutingEntry(ROUTE_HANDLE_ESE, 0x02, 0x01, 0x04) == NFA_STATUS_FAILED);
    ASSERT_TRUE(rm.SetRoutingEntry(0x01, 0x02, 0x00, 0x3B) == NFA_STATUS_FAILED);
}

/**
 * @tc.name: DoNfaCeDataEvt002
 * @tc.desc: Test DoNfaCeDataEvt with continue status and zero length keeps buffer.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, DoNfaCeDataEvt002, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    std::shared_ptr<TestCeHostListener> listener = std::make_shared<TestCeHostListener>();
    NfccNciAdapter::GetInstance().SetCeHostListener(listener);
    rm.mRxDataBuffer.clear();

    uint8_t raw[] = {0x01, 0x02};
    tNFA_CE_DATA ceData{};
    ceData.status = NFC_STATUS_CONTINUE;
    ceData.len = 0;
    ceData.p_data = raw;
    rm.DoNfaCeDataEvt(ceData);
    ASSERT_TRUE(rm.mRxDataBuffer.empty());
    ASSERT_TRUE(listener->dataCount == 0);

    NfccNciAdapter::GetInstance().SetCeHostListener(std::weak_ptr<INciCeInterface::ICeHostListener>());
}

/**
 * @tc.name: DoNfaCeDataEvt003
 * @tc.desc: Test DoNfaCeDataEvt with ok status and zero length notifies empty data.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, DoNfaCeDataEvt003, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    std::shared_ptr<TestCeHostListener> listener = std::make_shared<TestCeHostListener>();
    NfccNciAdapter::GetInstance().SetCeHostListener(listener);
    rm.mRxDataBuffer.clear();

    uint8_t raw[] = {0x01, 0x02};
    tNFA_CE_DATA ceData{};
    ceData.status = NFA_STATUS_OK;
    ceData.len = 0;
    ceData.p_data = raw;
    rm.DoNfaCeDataEvt(ceData);
    ASSERT_TRUE(rm.mRxDataBuffer.empty());
    ASSERT_TRUE(listener->dataCount == 1);
    ASSERT_TRUE(listener->lastData.empty());

    NfccNciAdapter::GetInstance().SetCeHostListener(std::weak_ptr<INciCeInterface::ICeHostListener>());
}

/**
 * @tc.name: CommitRouting002
 * @tc.desc: Test CommitRouting returns false when ee info unchanged and update fails.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, CommitRouting002, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    bool savedChanged = rm.isEeInfoChanged_;
    rm.isEeInfoChanged_ = false;
    bool ret = rm.CommitRouting();
    rm.isEeInfoChanged_ = savedChanged;
    ASSERT_TRUE(!ret);
}

/**
 * @tc.name: UpdateEeTechRouteSetting002
 * @tc.desc: Test UpdateEeTechRouteSetting returns zero mask when no route configured.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, UpdateEeTechRouteSetting002, TestSize.Level1)
{
    RoutingManager &rm = RoutingManager::GetInstance();
    uint32_t savedOffHost = rm.defaultOffHostRoute_;
    uint32_t savedFelica = rm.defaultFelicaRoute_;
    rm.defaultOffHostRoute_ = 0;
    rm.defaultFelicaRoute_ = 0;
    rm.eeInfo_.num_ee = 1;
    rm.eeInfo_.ee_disc_info[0].ee_handle = 0x02;
    rm.eeInfo_.ee_disc_info[0].la_protocol = 1;
    rm.eeInfo_.ee_disc_info[0].lb_protocol = 1;
    rm.eeInfo_.ee_disc_info[0].lf_protocol = 1;
    uint8_t mask = rm.UpdateEeTechRouteSetting();
    rm.defaultOffHostRoute_ = savedOffHost;
    rm.defaultFelicaRoute_ = savedFelica;
    ASSERT_TRUE(mask == 0);
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
