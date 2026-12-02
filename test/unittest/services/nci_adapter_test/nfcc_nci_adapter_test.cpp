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
#include <gtest/gtest.h>
#include <thread>
#include "nfc_service.h"
#define private public
#include "nfcc_nci_adapter.h"
#undef private

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC::NCI;

namespace {
class AdapterTestCeHostListener : public INciCeInterface::ICeHostListener {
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

class NfccNciAdapterTest : public testing::Test {
public:
    static void SetUpTestCase() {}
    static void TearDownTestCase() {}
    void SetUp();
    void TearDown();

    static const int ISO_DEP_MAX_TRANSEIVE_LENGTH = 0xFEFF;
};

void NfccNciAdapterTest::SetUp()
{
}

void NfccNciAdapterTest::TearDown()
{
}

/**
 * @tc.name: NfccNciAdapterTest001
 * @tc.desc: Test Constructor
 * @tc.type: FUNC
 */
HWTEST_F(NfccNciAdapterTest, NfccNciAdapterTest001, TestSize.Level1)
{
    NCI::NfccNciAdapter adapterObj = NCI::NfccNciAdapter::GetInstance();
    EXPECT_TRUE(!adapterObj.IsTagActive());
}

/**
 * @tc.name: NfccNciAdapterTest002
 * @tc.desc: Test Initialize or Deinitialize
 * @tc.type: FUNC
 */
HWTEST_F(NfccNciAdapterTest, NfccNciAdapterTest002, TestSize.Level1)
{
    NCI::NfccNciAdapter adapterObj = NCI::NfccNciAdapter::GetInstance();
    NCI::NfccNciAdapter::GetInstance().ClearT3tIdentifiersCache();
    EXPECT_TRUE(NCI::NfccNciAdapter::GetInstance().GetLfT3tMax() == 0);
    NCI::NfccNciAdapter::GetInstance().IsNfcActive();
    adapterObj.Deinitialize();
    std::string rawData = "00a40400";
    adapterObj.SendRawFrame(rawData);
    EXPECT_TRUE(NCI::NfccNciAdapter::GetInstance().GetLastError() == 0);
}

/**
 * @tc.name: NfccNciAdapterTest003
 * @tc.desc: Test Connect or Disconnect
 * @tc.type: FUNC
 */
HWTEST_F(NfccNciAdapterTest, NfccNciAdapterTest003, TestSize.Level1)
{
    NCI::NfccNciAdapter adapterObj = NCI::NfccNciAdapter::GetInstance();
    adapterObj.SetScreenStatus(0xFF);
    adapterObj.Initialize();
    adapterObj.SetScreenStatus(0xFF);
    adapterObj.SetScreenStatus(0xFF);
    adapterObj.SetScreenStatus(0xF0);
    adapterObj.SetScreenStatus(0xF2);
    adapterObj.SetScreenStatus(0xF4);
    adapterObj.SetScreenStatus(0xF8);
    adapterObj.GetNciVersion();
    std::string t3tIdentifier = "00a4";
    EXPECT_TRUE(adapterObj.RegisterT3tIdentifier(t3tIdentifier));
    adapterObj.DeregisterT3tIdentifier(0);
    EXPECT_TRUE(adapterObj.CheckFirmware());
    adapterObj.Dump(0);
    adapterObj.FactoryReset();
    adapterObj.Shutdown();
    EXPECT_TRUE(!adapterObj.IsTagActive());

    EXPECT_TRUE(!adapterObj.IsRfEbabled());
}

/**
 * @tc.name: SendRawFrame002
 * @tc.desc: Test SendRawFrame with oversized data returns false.
 * @tc.type: FUNC
 */
HWTEST_F(NfccNciAdapterTest, SendRawFrame002, TestSize.Level1)
{
    NCI::NfccNciAdapter &adapter = NCI::NfccNciAdapter::GetInstance();
    std::string rawData(2 * 1000 + 1, 'a');
    ASSERT_TRUE(!adapter.SendRawFrame(rawData));
}

/**
 * @tc.name: GetDiscovryParam001
 * @tc.desc: Test GetDiscovryParam maps screen states to discovery masks.
 * @tc.type: FUNC
 */
HWTEST_F(NfccNciAdapterTest, GetDiscovryParam001, TestSize.Level1)
{
    NCI::NfccNciAdapter &adapter = NCI::NfccNciAdapter::GetInstance();
    ASSERT_TRUE(adapter.GetDiscovryParam(NFA_SCREEN_STATE_OFF_LOCKED, 0xFF) ==
        (NCI_POLLING_DH_DISABLE_MASK | NCI_LISTEN_DH_NFCEE_DISABLE_MASK));
    ASSERT_TRUE(adapter.GetDiscovryParam(NFA_SCREEN_STATE_OFF_UNLOCKED, 0xFF) ==
        (NCI_POLLING_DH_DISABLE_MASK | NCI_LISTEN_DH_NFCEE_DISABLE_MASK));
    ASSERT_TRUE(adapter.GetDiscovryParam(NFA_SCREEN_STATE_ON_LOCKED, NFA_SCREEN_POLLING_TAG_MASK) ==
        (NCI_POLLING_DH_ENABLE_MASK | NCI_LISTEN_DH_NFCEE_ENABLE_MASK));
    ASSERT_TRUE(adapter.GetDiscovryParam(NFA_SCREEN_STATE_ON_LOCKED, 0x00) ==
        (NCI_POLLING_DH_DISABLE_MASK | NCI_LISTEN_DH_NFCEE_ENABLE_MASK));
    ASSERT_TRUE(adapter.GetDiscovryParam(NFA_SCREEN_STATE_ON_UNLOCKED, 0xFF) ==
        (NCI_POLLING_DH_ENABLE_MASK | NCI_LISTEN_DH_NFCEE_ENABLE_MASK));
    ASSERT_TRUE(adapter.GetDiscovryParam(0xEE, 0xFF) ==
        (NCI_POLLING_DH_ENABLE_MASK | NCI_LISTEN_DH_NFCEE_ENABLE_MASK));
}

/**
 * @tc.name: OnCardEmulationData001
 * @tc.desc: Test OnCardEmulationData without listener returns directly.
 * @tc.type: FUNC
 */
HWTEST_F(NfccNciAdapterTest, OnCardEmulationData001, TestSize.Level1)
{
    NCI::NfccNciAdapter &adapter = NCI::NfccNciAdapter::GetInstance();
    adapter.SetCeHostListener(std::weak_ptr<INciCeInterface::ICeHostListener>());
    adapter.OnCardEmulationData(std::vector<uint8_t> {0x01});
    ASSERT_TRUE(!adapter.isRfFieldOn());
}

/**
 * @tc.name: OnCardEmulationData002
 * @tc.desc: Test OnCardEmulationData forwards data to registered listener.
 * @tc.type: FUNC
 */
HWTEST_F(NfccNciAdapterTest, OnCardEmulationData002, TestSize.Level1)
{
    NCI::NfccNciAdapter &adapter = NCI::NfccNciAdapter::GetInstance();
    std::shared_ptr<AdapterTestCeHostListener> listener = std::make_shared<AdapterTestCeHostListener>();
    adapter.SetCeHostListener(listener);
    adapter.OnCardEmulationData(std::vector<uint8_t> {0x01, 0x02});
    ASSERT_TRUE(listener->dataCount == 1);
    ASSERT_TRUE(listener->lastData.size() == 2);
    adapter.SetCeHostListener(std::weak_ptr<INciCeInterface::ICeHostListener>());
}

/**
 * @tc.name: OnCardEmulationActivated001
 * @tc.desc: Test OnCardEmulationActivated notifies registered listener.
 * @tc.type: FUNC
 */
HWTEST_F(NfccNciAdapterTest, OnCardEmulationActivated001, TestSize.Level1)
{
    NCI::NfccNciAdapter &adapter = NCI::NfccNciAdapter::GetInstance();
    std::shared_ptr<AdapterTestCeHostListener> listener = std::make_shared<AdapterTestCeHostListener>();
    adapter.SetCeHostListener(listener);
    adapter.OnCardEmulationActivated();
    ASSERT_TRUE(listener->activated);
    adapter.SetCeHostListener(std::weak_ptr<INciCeInterface::ICeHostListener>());
}

/**
 * @tc.name: OnCardEmulationDeactivated001
 * @tc.desc: Test OnCardEmulationDeactivated notifies registered listener.
 * @tc.type: FUNC
 */
HWTEST_F(NfccNciAdapterTest, OnCardEmulationDeactivated001, TestSize.Level1)
{
    NCI::NfccNciAdapter &adapter = NCI::NfccNciAdapter::GetInstance();
    std::shared_ptr<AdapterTestCeHostListener> listener = std::make_shared<AdapterTestCeHostListener>();
    adapter.SetCeHostListener(listener);
    adapter.OnCardEmulationDeactivated();
    ASSERT_TRUE(listener->deactivated);
    adapter.SetCeHostListener(std::weak_ptr<INciCeInterface::ICeHostListener>());
}

/**
 * @tc.name: NfcConnectionCallback001
 * @tc.desc: Test NfcConnectionCallback with null event data returns directly.
 * @tc.type: FUNC
 */
HWTEST_F(NfccNciAdapterTest, NfcConnectionCallback001, TestSize.Level1)
{
    NCI::NfccNciAdapter::NfcConnectionCallback(NFA_POLL_ENABLED_EVT, nullptr);
    ASSERT_TRUE(!NCI::NfccNciAdapter::GetInstance().IsNfcActive());
}

/**
 * @tc.name: EnableDiscovery001
 * @tc.desc: Test EnableDiscovery returns directly when nfc is not active.
 * @tc.type: FUNC
 */
HWTEST_F(NfccNciAdapterTest, EnableDiscovery001, TestSize.Level1)
{
    NCI::NfccNciAdapter &adapter = NCI::NfccNciAdapter::GetInstance();
    adapter.EnableDiscovery(0, false, false, false);
    ASSERT_TRUE(!adapter.IsNfcActive());
}

/**
 * @tc.name: DisableDiscovery001
 * @tc.desc: Test DisableDiscovery returns directly when nfc is not active.
 * @tc.type: FUNC
 */
HWTEST_F(NfccNciAdapterTest, DisableDiscovery001, TestSize.Level1)
{
    NCI::NfccNciAdapter &adapter = NCI::NfccNciAdapter::GetInstance();
    adapter.DisableDiscovery();
    ASSERT_TRUE(!adapter.IsNfcActive());
}

/**
 * @tc.name: SetScreenStatus002
 * @tc.desc: Test SetScreenStatus keeps screen state when nfc is not active.
 * @tc.type: FUNC
 */
HWTEST_F(NfccNciAdapterTest, SetScreenStatus002, TestSize.Level1)
{
    NCI::NfccNciAdapter &adapter = NCI::NfccNciAdapter::GetInstance();
    unsigned char savedState = adapter.curScreenState_;
    adapter.SetScreenStatus(NFA_SCREEN_STATE_ON_UNLOCKED);
    ASSERT_TRUE(adapter.curScreenState_ == savedState);
    ASSERT_TRUE(!adapter.IsNfcActive());
}
}
}
}
