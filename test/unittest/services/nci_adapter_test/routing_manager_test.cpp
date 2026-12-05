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
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "nfa_api.h"
#include "nfc_brcm_defs.h"
#include "nfc_sdk_common.h"
#include "nfcc_nci_adapter.h"
#include "routing_manager.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
const tNFA_HANDLE TEST_ROUTE_HANDLE_HOST = 0x400;
const tNFA_HANDLE TEST_ROUTE_HANDLE_ESE = 0x4C0;
const tNFA_HANDLE TEST_ROUTE_HANDLE_UICC1 = 0x480;
const tNFA_HANDLE TEST_ROUTE_HANDLE_UICC2 = 0x481;
const uint32_t TEST_PROTO_ROUTE_POWER_ESE = 0x013B;
const uint32_t TEST_PROTO_ROUTE_POWER_SIM1 = 0x023B;

class TestRoutingCeListener : public NCI::INciCeInterface::ICeHostListener {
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
 * @tc.desc: Test RoutingManager GetEeHandle map route destinations and default.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, GetEeHandle001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    ASSERT_TRUE(instance.GetEeHandle(0x00) == TEST_ROUTE_HANDLE_HOST);
    ASSERT_TRUE(instance.GetEeHandle(0x01) == TEST_ROUTE_HANDLE_ESE);
    ASSERT_TRUE(instance.GetEeHandle(0x02) == TEST_ROUTE_HANDLE_UICC1);
    ASSERT_TRUE(instance.GetEeHandle(0x03) == TEST_ROUTE_HANDLE_UICC2);
    ASSERT_TRUE(instance.GetEeHandle(0x09) == TEST_ROUTE_HANDLE_HOST);
}

/**
 * @tc.name: GetDefaultProtoRouteAndPower001
 * @tc.desc: Test RoutingManager GetDefaultProtoRouteAndPower with ese and sim.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, GetDefaultProtoRouteAndPower001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    uint32_t esePower = instance.GetDefaultProtoRouteAndPower(
        static_cast<int>(KITS::DefaultPaymentType::TYPE_ESE));
    ASSERT_TRUE(esePower == TEST_PROTO_ROUTE_POWER_ESE);
    uint32_t simPower = instance.GetDefaultProtoRouteAndPower(0);
    ASSERT_TRUE(simPower == TEST_PROTO_ROUTE_POWER_SIM1);
}

/**
 * @tc.name: GetProtoMaskFromTechMask001
 * @tc.desc: Test RoutingManager GetProtoMaskFromTechMask with each technology.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, GetProtoMaskFromTechMask001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    uint32_t techA = NFA_TECHNOLOGY_MASK_A;
    ASSERT_TRUE(instance.GetProtoMaskFromTechMask(techA) == NFA_PROTOCOL_MASK_ISO_DEP);
    ASSERT_TRUE((techA & NFA_TECHNOLOGY_MASK_A) == 0);
    uint32_t techB = NFA_TECHNOLOGY_MASK_B;
    ASSERT_TRUE(instance.GetProtoMaskFromTechMask(techB) == NFA_PROTOCOL_MASK_NFC_DEP);
    uint32_t techF = NFA_TECHNOLOGY_MASK_F;
    ASSERT_TRUE(instance.GetProtoMaskFromTechMask(techF) == NFA_PROTOCOL_MASK_T3T);
    uint32_t techV = NFA_TECHNOLOGY_MASK_V;
    ASSERT_TRUE(instance.GetProtoMaskFromTechMask(techV) == NFC_PROTOCOL_MASK_ISO7816);
    uint32_t mixed = NFA_TECHNOLOGY_MASK_A | NFA_TECHNOLOGY_MASK_B;
    ASSERT_TRUE(instance.GetProtoMaskFromTechMask(mixed) == NFA_PROTOCOL_MASK_ISO_DEP);
    ASSERT_TRUE((mixed & NFA_TECHNOLOGY_MASK_B) != 0);
    uint32_t none = 0;
    ASSERT_TRUE(instance.GetProtoMaskFromTechMask(none) == 0);
}

/**
 * @tc.name: ComputeRoutingParams001
 * @tc.desc: Test RoutingManager ComputeRoutingParams with ese and sim type.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, ComputeRoutingParams001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    ASSERT_TRUE(instance.ComputeRoutingParams(
        static_cast<int>(KITS::DefaultPaymentType::TYPE_ESE)) == true);
    ASSERT_TRUE(instance.ComputeRoutingParams(0) == true);
}

/**
 * @tc.name: AddAidRouting001
 * @tc.desc: Test RoutingManager AddAidRouting without nfa stack.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, AddAidRouting001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    ASSERT_TRUE(instance.AddAidRouting("A000000001", 0x4C0, 0, 0x3B) == false);
}

/**
 * @tc.name: ClearAidTable001
 * @tc.desc: Test RoutingManager ClearAidTable without nfa stack.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, ClearAidTable001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    ASSERT_TRUE(instance.ClearAidTable() == false);
}

/**
 * @tc.name: SetRoutingEntry001
 * @tc.desc: Test RoutingManager SetRoutingEntry with tech and proto routing.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, SetRoutingEntry001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    ASSERT_TRUE(instance.SetRoutingEntry(0x01, 0x03, 0x00, 0x3B) == false);
    ASSERT_TRUE(instance.SetRoutingEntry(0x02, 0x01, 0x00, 0x3B) == false);
    ASSERT_TRUE(instance.SetRoutingEntry(0x02, 0x10, 0x01, 0x3B) == false);
    uint8_t savedMask = instance.hostListenTechMask_;
    instance.hostListenTechMask_ = 0;
    ASSERT_TRUE(instance.SetRoutingEntry(0x01, 0x03, 0x01, 0x3B) == false);
    instance.hostListenTechMask_ = savedMask;
}

/**
 * @tc.name: SetRoutingEntry002
 * @tc.desc: Test RoutingManager SetRoutingEntry with unknown type and power.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, SetRoutingEntry002, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    ASSERT_TRUE(instance.SetRoutingEntry(0x01, 0x01, 0x01, 0x04) == false);
    ASSERT_TRUE(instance.SetRoutingEntry(0x4C0, 0x02, 0x01, 0x04) == false);
    ASSERT_TRUE(instance.SetRoutingEntry(0x01, 0x02, 0x00, 0x3B) == false);
}

/**
 * @tc.name: RegisterRoutingEntry001
 * @tc.desc: Test RoutingManager register proto and tech routing entry keep secure flag.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, RegisterRoutingEntry001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    instance.isSecureNfcEnabled_ = true;
    instance.RegisterProtoRoutingEntry(TEST_ROUTE_HANDLE_ESE, 1, 1, 1, 1, 1, 1);
    instance.RegisterTechRoutingEntry(TEST_ROUTE_HANDLE_ESE, 1, 1, 1, 1, 1, 1);
    ASSERT_TRUE(instance.isSecureNfcEnabled_ == true);
    instance.isSecureNfcEnabled_ = false;
    instance.RegisterProtoRoutingEntry(TEST_ROUTE_HANDLE_ESE, 1, 1, 1, 1, 1, 1);
    instance.RegisterTechRoutingEntry(TEST_ROUTE_HANDLE_ESE, 1, 1, 1, 1, 1, 1);
    ASSERT_TRUE(instance.isSecureNfcEnabled_ == false);
}

/**
 * @tc.name: ClearRoutingEntry001
 * @tc.desc: Test RoutingManager ClearRoutingEntry without nfa stack.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, ClearRoutingEntry001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    ASSERT_TRUE(instance.ClearRoutingEntry(0x00) == false);
    ASSERT_TRUE(instance.ClearRoutingEntry(0x01) == false);
    ASSERT_TRUE(instance.ClearRoutingEntry(0x02) == false);
    ASSERT_TRUE(instance.ClearRoutingEntry(0x03) == false);
}

/**
 * @tc.name: UpdateDefaultProtoRoute001
 * @tc.desc: Test RoutingManager UpdateDefaultProtoRoute keep routing state.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, UpdateDefaultProtoRoute001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    uint32_t savedRoute = instance.defaultIsoDepRoute_;
    bool savedSecure = instance.isSecureNfcEnabled_;
    instance.defaultIsoDepRoute_ = NFC_DH_ID;
    instance.isSecureNfcEnabled_ = false;
    instance.UpdateDefaultProtoRoute();
    ASSERT_TRUE(instance.defaultIsoDepRoute_ == NFC_DH_ID);
    instance.defaultIsoDepRoute_ = 0x01 | NFA_HANDLE_GROUP_EE;
    instance.isSecureNfcEnabled_ = true;
    instance.UpdateDefaultProtoRoute();
    ASSERT_TRUE(instance.isSecureNfcEnabled_ == true);
    instance.defaultIsoDepRoute_ = savedRoute;
    instance.isSecureNfcEnabled_ = savedSecure;
}

/**
 * @tc.name: SetOffHostNfceeTechMask001
 * @tc.desc: Test RoutingManager SetOffHostNfceeTechMask keep default route.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, SetOffHostNfceeTechMask001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    uint32_t savedRoute = instance.defaultOffHostRoute_;
    instance.SetOffHostNfceeTechMask();
    ASSERT_TRUE(instance.defaultOffHostRoute_ == savedRoute);
}

/**
 * @tc.name: IsTypeABSupportedInEe001
 * @tc.desc: Test RoutingManager IsTypeABSupportedInEe without ee info.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, IsTypeABSupportedInEe001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    ASSERT_TRUE(instance.IsTypeABSupportedInEe(TEST_ROUTE_HANDLE_ESE) == false);
    ASSERT_TRUE(instance.IsTypeABSupportedInEe(NFA_HANDLE_GROUP_EE | 0x01) == false);
}

/**
 * @tc.name: UpdateDefaultRoute001
 * @tc.desc: Test RoutingManager UpdateDefaultRoute keep system code default.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, UpdateDefaultRoute001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    int savedSysCode = instance.defaultSysCode_;
    instance.UpdateDefaultRoute();
    ASSERT_TRUE(instance.defaultSysCode_ == savedSysCode);
}

/**
 * @tc.name: OnNfcDeinit001
 * @tc.desc: Test RoutingManager OnNfcDeinit early return and deinit flag.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, OnNfcDeinit001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    uint32_t savedOffHost = instance.defaultOffHostRoute_;
    uint32_t savedFelica = instance.defaultFelicaRoute_;
    bool savedDeinit = instance.isDeinitializing_;
    instance.defaultOffHostRoute_ = 0;
    instance.defaultFelicaRoute_ = 0;
    instance.isDeinitializing_ = false;
    instance.OnNfcDeinit();
    ASSERT_TRUE(instance.isDeinitializing_ == false);
    instance.defaultOffHostRoute_ = 0x01;
    instance.defaultFelicaRoute_ = 0x02;
    instance.isDeinitializing_ = false;
    instance.OnNfcDeinit();
    ASSERT_TRUE(instance.isDeinitializing_ == true);
    instance.defaultOffHostRoute_ = savedOffHost;
    instance.defaultFelicaRoute_ = savedFelica;
    instance.isDeinitializing_ = savedDeinit;
}

/**
 * @tc.name: ClearAllEventsDeinitialize001
 * @tc.desc: Test RoutingManager ClearAllEvents and Deinitialize set deinit flag.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, ClearAllEventsDeinitialize001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    bool savedSecure = instance.isSecureNfcEnabled_;
    instance.ClearAllEvents();
    ASSERT_TRUE(instance.isSecureNfcEnabled_ == savedSecure);
    uint32_t savedOffHost = instance.defaultOffHostRoute_;
    uint32_t savedFelica = instance.defaultFelicaRoute_;
    bool savedDeinit = instance.isDeinitializing_;
    instance.defaultOffHostRoute_ = 0x01;
    instance.defaultFelicaRoute_ = 0x02;
    instance.isDeinitializing_ = false;
    instance.Deinitialize();
    ASSERT_TRUE(instance.isDeinitializing_ == true);
    instance.defaultOffHostRoute_ = savedOffHost;
    instance.defaultFelicaRoute_ = savedFelica;
    instance.isDeinitializing_ = savedDeinit;
}

/**
 * @tc.name: UpdateEeTechRouteSetting001
 * @tc.desc: Test RoutingManager UpdateEeTechRouteSetting build technology masks.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, UpdateEeTechRouteSetting001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    tNFA_EE_DISCOVER_REQ savedInfo = instance.eeInfo_;
    uint32_t savedOffHost = instance.defaultOffHostRoute_;
    uint32_t savedFelica = instance.defaultFelicaRoute_;
    bool savedSecure = instance.isSecureNfcEnabled_;
    instance.eeInfo_.num_ee = 0;
    ASSERT_TRUE(instance.UpdateEeTechRouteSetting() == 0);
    instance.defaultOffHostRoute_ = 0x01;
    instance.defaultFelicaRoute_ = 0x02;
    instance.isSecureNfcEnabled_ = false;
    instance.eeInfo_.num_ee = 2;
    instance.eeInfo_.ee_disc_info[0].ee_handle = 0x01 | NFA_HANDLE_GROUP_EE;
    instance.eeInfo_.ee_disc_info[0].la_protocol = 1;
    instance.eeInfo_.ee_disc_info[0].lb_protocol = 1;
    instance.eeInfo_.ee_disc_info[0].lf_protocol = 0;
    instance.eeInfo_.ee_disc_info[1].ee_handle = 0x02 | NFA_HANDLE_GROUP_EE;
    instance.eeInfo_.ee_disc_info[1].la_protocol = 0;
    instance.eeInfo_.ee_disc_info[1].lb_protocol = 0;
    instance.eeInfo_.ee_disc_info[1].lf_protocol = 1;
    tNFA_TECHNOLOGY_MASK mask = instance.UpdateEeTechRouteSetting();
    ASSERT_TRUE((mask & NFA_TECHNOLOGY_MASK_A) != 0);
    ASSERT_TRUE((mask & NFA_TECHNOLOGY_MASK_B) != 0);
    ASSERT_TRUE((mask & NFA_TECHNOLOGY_MASK_F) != 0);
    instance.eeInfo_ = savedInfo;
    instance.defaultOffHostRoute_ = savedOffHost;
    instance.defaultFelicaRoute_ = savedFelica;
    instance.isSecureNfcEnabled_ = savedSecure;
}

/**
 * @tc.name: UpdateEeTechRouteSetting002
 * @tc.desc: Test RoutingManager UpdateEeTechRouteSetting with no matched route.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, UpdateEeTechRouteSetting002, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    uint32_t savedOffHost = instance.defaultOffHostRoute_;
    uint32_t savedFelica = instance.defaultFelicaRoute_;
    instance.defaultOffHostRoute_ = 0;
    instance.defaultFelicaRoute_ = 0;
    instance.eeInfo_.num_ee = 1;
    instance.eeInfo_.ee_disc_info[0].ee_handle = 0x02;
    instance.eeInfo_.ee_disc_info[0].la_protocol = 1;
    instance.eeInfo_.ee_disc_info[0].lb_protocol = 1;
    instance.eeInfo_.ee_disc_info[0].lf_protocol = 1;
    uint32_t mask = instance.UpdateEeTechRouteSetting();
    instance.defaultOffHostRoute_ = savedOffHost;
    instance.defaultFelicaRoute_ = savedFelica;
    ASSERT_TRUE(mask == 0);
}

/**
 * @tc.name: SetDefaultAidRoute001
 * @tc.desc: Test RoutingManager SetDefaultAidRoute keep secure nfc flag.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, SetDefaultAidRoute001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    bool savedSecure = instance.isSecureNfcEnabled_;
    instance.isSecureNfcEnabled_ = false;
    instance.SetDefaultAidRoute(static_cast<int>(KITS::DefaultPaymentType::TYPE_ESE));
    ASSERT_TRUE(instance.isSecureNfcEnabled_ == false);
    instance.isSecureNfcEnabled_ = true;
    instance.SetDefaultAidRoute(0);
    ASSERT_TRUE(instance.isSecureNfcEnabled_ == true);
    instance.isSecureNfcEnabled_ = savedSecure;
}

/**
 * @tc.name: CommitRouting001
 * @tc.desc: Test RoutingManager CommitRouting reset ee info changed flag.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, CommitRouting001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    tNFA_EE_DISCOVER_REQ savedInfo = instance.eeInfo_;
    bool savedChanged = instance.isEeInfoChanged_;
    instance.eeInfo_.num_ee = 0;
    instance.isEeInfoChanged_ = true;
    instance.CommitRouting();
    ASSERT_TRUE(instance.isEeInfoChanged_ == false);
    instance.eeInfo_ = savedInfo;
    instance.isEeInfoChanged_ = savedChanged;
}

/**
 * @tc.name: CommitRouting002
 * @tc.desc: Test RoutingManager CommitRouting without changed ee info.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, CommitRouting002, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    bool savedChanged = instance.isEeInfoChanged_;
    instance.isEeInfoChanged_ = false;
    bool ret = instance.CommitRouting();
    instance.isEeInfoChanged_ = savedChanged;
    ASSERT_TRUE(ret == false);
}

/**
 * @tc.name: Initialize001
 * @tc.desc: Test RoutingManager Initialize clear buffer and fail without nfa stack.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, Initialize001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    instance.mRxDataBuffer.push_back(0x01);
    ASSERT_TRUE(instance.Initialize() == false);
    ASSERT_TRUE(instance.mRxDataBuffer.empty() == true);
}

/**
 * @tc.name: DoNfaEeAddOrRemoveAidEvent001
 * @tc.desc: Test RoutingManager DoNfaEeAddOrRemoveAidEvent update aid flag.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, DoNfaEeAddOrRemoveAidEvent001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    tNFA_EE_CBACK_DATA eventData {};
    eventData.status = NFA_STATUS_OK;
    instance.DoNfaEeAddOrRemoveAidEvent(&eventData);
    ASSERT_TRUE(instance.isAidRoutingConfigured_ == true);
    eventData.status = NFA_STATUS_FAILED;
    instance.DoNfaEeAddOrRemoveAidEvent(&eventData);
    ASSERT_TRUE(instance.isAidRoutingConfigured_ == false);
}

/**
 * @tc.name: DoNfaEeDeregisterEvent001
 * @tc.desc: Test RoutingManager DoNfaEeDeregisterEvent clear ee info and deinit flags.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, DoNfaEeDeregisterEvent001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    tNFA_EE_CBACK_DATA eventData {};
    instance.isEeInfoReceived_ = true;
    instance.isDeinitializing_ = true;
    instance.DoNfaEeDeregisterEvent(&eventData);
    ASSERT_TRUE(instance.isEeInfoReceived_ == false);
    ASSERT_TRUE(instance.isDeinitializing_ == false);
}

/**
 * @tc.name: DoNfaEeDiscoverReqEvent001
 * @tc.desc: Test RoutingManager DoNfaEeDiscoverReqEvent ee info state transitions.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, DoNfaEeDiscoverReqEvent001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    tNFA_EE_CBACK_DATA eventData {};
    eventData.discover_req.num_ee = 0;
    instance.isEeInfoReceived_ = false;
    instance.isDeinitializing_ = false;
    instance.isEeInfoChanged_ = false;
    instance.DoNfaEeDiscoverReqEvent(&eventData);
    ASSERT_TRUE(instance.isEeInfoReceived_ == true);
    ASSERT_TRUE(instance.isEeInfoChanged_ == false);
    instance.isEeInfoReceived_ = true;
    instance.isDeinitializing_ = false;
    instance.isEeInfoChanged_ = false;
    instance.DoNfaEeDiscoverReqEvent(&eventData);
    ASSERT_TRUE(instance.isEeInfoChanged_ == true);
    instance.isEeInfoReceived_ = true;
    instance.isDeinitializing_ = true;
    instance.isEeInfoChanged_ = false;
    instance.DoNfaEeDiscoverReqEvent(&eventData);
    ASSERT_TRUE(instance.isEeInfoChanged_ == false);
    instance.isDeinitializing_ = false;
}

/**
 * @tc.name: EventNotifiers001
 * @tc.desc: Test RoutingManager ee event notifiers keep deinit state.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, EventNotifiers001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    tNFA_EE_CBACK_DATA eventData {};
    eventData.mode_set.status = NFA_STATUS_OK;
    eventData.mode_set.ee_handle = TEST_ROUTE_HANDLE_ESE;
    bool savedDeinit = instance.isDeinitializing_;
    instance.DoNfaEeModeSetEvent(&eventData);
    instance.DoNfaEeRegisterEvent();
    instance.DoNfaEeUpdateEvent();
    instance.NotifyRoutingEvent();
    instance.DoNfaEeRegisterEvt();
    ASSERT_TRUE(instance.isDeinitializing_ == savedDeinit);
}

/**
 * @tc.name: NfaEeCallback001
 * @tc.desc: Test RoutingManager NfaEeCallback dispatch ee events.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, NfaEeCallback001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    tNFA_EE_CBACK_DATA eventData {};
    instance.isAidRoutingConfigured_ = false;
    NCI::RoutingManager::NfaEeCallback(NFA_EE_ADD_AID_EVT, nullptr);
    ASSERT_TRUE(instance.isAidRoutingConfigured_ == false);
    eventData.status = NFA_STATUS_OK;
    NCI::RoutingManager::NfaEeCallback(NFA_EE_ADD_AID_EVT, &eventData);
    ASSERT_TRUE(instance.isAidRoutingConfigured_ == true);
    eventData.status = NFA_STATUS_FAILED;
    NCI::RoutingManager::NfaEeCallback(NFA_EE_REMOVE_AID_EVT, &eventData);
    ASSERT_TRUE(instance.isAidRoutingConfigured_ == false);
    instance.isEeInfoReceived_ = true;
    instance.isDeinitializing_ = true;
    NCI::RoutingManager::NfaEeCallback(NFA_EE_DEREGISTER_EVT, &eventData);
    ASSERT_TRUE(instance.isEeInfoReceived_ == false);
    ASSERT_TRUE(instance.isDeinitializing_ == false);
    eventData.discover_req.num_ee = 0;
    instance.isEeInfoReceived_ = false;
    instance.isDeinitializing_ = false;
    instance.isEeInfoChanged_ = false;
    NCI::RoutingManager::NfaEeCallback(NFA_EE_DISCOVER_REQ_EVT, &eventData);
    ASSERT_TRUE(instance.isEeInfoReceived_ == true);
    ASSERT_TRUE(instance.isEeInfoChanged_ == false);
    instance.isDeinitializing_ = false;
    tNFA_EE_EVT events[] = {
        NFA_EE_REGISTER_EVT, NFA_EE_MODE_SET_EVT, NFA_EE_SET_TECH_CFG_EVT, NFA_EE_CLEAR_TECH_CFG_EVT,
        NFA_EE_SET_PROTO_CFG_EVT, NFA_EE_CLEAR_PROTO_CFG_EVT, NFA_EE_ACTION_EVT, NFA_EE_NO_CB_ERR_EVT,
        NFA_EE_ADD_SYSCODE_EVT, NFA_EE_REMOVE_SYSCODE_EVT, NFA_EE_NEW_EE_EVT, NFA_EE_UPDATED_EVT,
        NFA_EE_PWR_AND_LINK_CTRL_EVT, static_cast<tNFA_EE_EVT>(0xFF)
    };
    for (auto event : events) {
        NCI::RoutingManager::NfaEeCallback(event, &eventData);
    }
    ASSERT_TRUE(instance.mRxDataBuffer.empty() == true);
}

/**
 * @tc.name: DoNfaCeDataEvt001
 * @tc.desc: Test RoutingManager DoNfaCeDataEvt buffer and flush ce data.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, DoNfaCeDataEvt001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    std::shared_ptr<TestRoutingCeListener> listener = std::make_shared<TestRoutingCeListener>();
    NCI::NfccNciAdapter::GetInstance().SetCeHostListener(listener);
    instance.mRxDataBuffer.clear();
    uint8_t raw[] = {0x01, 0x02, 0x03};
    tNFA_CE_DATA ceData {};
    ceData.status = NFC_STATUS_CONTINUE;
    ceData.len = 2;
    ceData.p_data = raw;
    instance.DoNfaCeDataEvt(ceData);
    ASSERT_TRUE(instance.mRxDataBuffer.size() == 2);
    ASSERT_TRUE(listener->dataCount == 0);
    ceData.status = NFA_STATUS_OK;
    ceData.len = 1;
    ceData.p_data = &raw[2];
    instance.DoNfaCeDataEvt(ceData);
    ASSERT_TRUE(instance.mRxDataBuffer.empty() == true);
    ASSERT_TRUE(listener->dataCount == 1);
    ASSERT_TRUE(listener->lastData.size() == 3);
    ceData.status = NFA_STATUS_FAILED;
    ceData.len = 2;
    ceData.p_data = raw;
    instance.DoNfaCeDataEvt(ceData);
    ASSERT_TRUE(listener->dataCount == 2);
    ASSERT_TRUE(listener->lastData.empty() == true);
    NCI::NfccNciAdapter::GetInstance().SetCeHostListener(std::weak_ptr<NCI::INciCeInterface::ICeHostListener>());
}

/**
 * @tc.name: DoNfaCeDataEvt002
 * @tc.desc: Test RoutingManager DoNfaCeDataEvt with continue status and zero length.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, DoNfaCeDataEvt002, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    std::shared_ptr<TestRoutingCeListener> listener = std::make_shared<TestRoutingCeListener>();
    NCI::NfccNciAdapter::GetInstance().SetCeHostListener(listener);
    instance.mRxDataBuffer.clear();
    uint8_t raw[] = {0x01, 0x02};
    tNFA_CE_DATA ceData {};
    ceData.status = NFC_STATUS_CONTINUE;
    ceData.len = 0;
    ceData.p_data = raw;
    instance.DoNfaCeDataEvt(ceData);
    ASSERT_TRUE(instance.mRxDataBuffer.empty() == true);
    ASSERT_TRUE(listener->dataCount == 0);
    NCI::NfccNciAdapter::GetInstance().SetCeHostListener(std::weak_ptr<NCI::INciCeInterface::ICeHostListener>());
}

/**
 * @tc.name: DoNfaCeDataEvt003
 * @tc.desc: Test RoutingManager DoNfaCeDataEvt with ok status and zero length.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, DoNfaCeDataEvt003, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    std::shared_ptr<TestRoutingCeListener> listener = std::make_shared<TestRoutingCeListener>();
    NCI::NfccNciAdapter::GetInstance().SetCeHostListener(listener);
    instance.mRxDataBuffer.clear();
    uint8_t raw[] = {0x01, 0x02};
    tNFA_CE_DATA ceData {};
    ceData.status = NFA_STATUS_OK;
    ceData.len = 0;
    ceData.p_data = raw;
    instance.DoNfaCeDataEvt(ceData);
    ASSERT_TRUE(instance.mRxDataBuffer.empty() == true);
    ASSERT_TRUE(listener->dataCount == 1);
    ASSERT_TRUE(listener->lastData.empty() == true);
    NCI::NfccNciAdapter::GetInstance().SetCeHostListener(std::weak_ptr<NCI::INciCeInterface::ICeHostListener>());
}

/**
 * @tc.name: NfaCeStackCallback001
 * @tc.desc: Test RoutingManager NfaCeStackCallback dispatch ce events.
 * @tc.type: FUNC
 */
HWTEST_F(RoutingManagerTest, NfaCeStackCallback001, TestSize.Level1)
{
    NCI::RoutingManager &instance = NCI::RoutingManager::GetInstance();
    std::shared_ptr<TestRoutingCeListener> listener = std::make_shared<TestRoutingCeListener>();
    NCI::NfccNciAdapter::GetInstance().SetCeHostListener(listener);
    instance.mRxDataBuffer.clear();
    NCI::RoutingManager::NfaCeStackCallback(NFA_CE_DATA_EVT, nullptr);
    ASSERT_TRUE(listener->dataCount == 0);
    uint8_t raw[] = {0x0A, 0x0B};
    tNFA_CONN_EVT_DATA evt {};
    evt.ce_data.status = NFA_STATUS_OK;
    evt.ce_data.len = 2;
    evt.ce_data.p_data = raw;
    NCI::RoutingManager::NfaCeStackCallback(NFA_CE_DATA_EVT, &evt);
    ASSERT_TRUE(listener->dataCount == 1);
    ASSERT_TRUE(listener->lastData.size() == 2);
    NCI::RoutingManager::NfaCeStackCallback(NFA_EE_REGISTER_EVT, &evt);
    NCI::RoutingManager::NfaCeStackCallback(NFA_CE_ACTIVATED_EVT, &evt);
    ASSERT_TRUE(listener->activated == true);
    NCI::RoutingManager::NfaCeStackCallback(NFA_DEACTIVATED_EVT, &evt);
    ASSERT_TRUE(listener->deactivated == true);
    NCI::RoutingManager::NfaCeStackCallback(NFA_CE_DEACTIVATED_EVT, &evt);
    ASSERT_TRUE(listener->deactivated == true);
    NCI::RoutingManager::NfaCeStackCallback(0xFF, &evt);
    ASSERT_TRUE(listener->dataCount == 1);
    NCI::NfccNciAdapter::GetInstance().SetCeHostListener(std::weak_ptr<NCI::INciCeInterface::ICeHostListener>());
}
}
}
}
