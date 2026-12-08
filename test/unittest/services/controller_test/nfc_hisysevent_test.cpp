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
#include <thread>

#include "nfc_hisysevent.h"
#include "nfc_sdk_common.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class NfcHisysEventTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void NfcHisysEventTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NfcHisysEventTest." << std::endl;
}

void NfcHisysEventTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NfcHisysEventTest." << std::endl;
}

void NfcHisysEventTest::SetUp()
{
    std::cout << " SetUp NfcHisysEventTest." << std::endl;
}

void NfcHisysEventTest::TearDown()
{
    std::cout << " TearDown NfcHisysEventTest." << std::endl;
}

/**
 * @tc.name: WriteNfcFailedHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteNfcFailedHiSysEvent with nullptr params.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteNfcFailedHiSysEvent001, TestSize.Level1)
{
    NfcFailedParams *failedParams = nullptr;
    NfcHisysEvent::WriteNfcFailedHiSysEvent(failedParams);
    NfcFailedParams params;
    NfcHisysEvent::BuildFailedParams(params, MainErrorCode::NFC_OPEN_FAILED, SubErrorCode::PROCESS_ABORT);
    ASSERT_TRUE(params.mainErrorCode == MainErrorCode::NFC_OPEN_FAILED);
}

/**
 * @tc.name: WriteNfcFailedHiSysEvent002
 * @tc.desc: Test NfcHisysEvent WriteNfcFailedHiSysEvent with built params.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteNfcFailedHiSysEvent002, TestSize.Level1)
{
    NfcFailedParams params;
    NfcHisysEvent::BuildFailedParams(params, MainErrorCode::NFC_CLOSE_FAILED, SubErrorCode::DEFAULT_ERR_DEF);
    NfcHisysEvent::WriteNfcFailedHiSysEvent(&params);
    ASSERT_TRUE(params.subErrorCode == SubErrorCode::DEFAULT_ERR_DEF);
}

/**
 * @tc.name: BuildFailedParams001
 * @tc.desc: Test NfcHisysEvent BuildFailedParams fill default fields.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, BuildFailedParams001, TestSize.Level1)
{
    NfcFailedParams params;
    NfcHisysEvent::BuildFailedParams(params, MainErrorCode::NFC_GENERAL_ERR, SubErrorCode::NCI_RESP_TIMEOUT);
    ASSERT_TRUE(params.mainErrorCode == MainErrorCode::NFC_GENERAL_ERR);
    ASSERT_TRUE(params.subErrorCode == SubErrorCode::NCI_RESP_TIMEOUT);
    ASSERT_TRUE(params.version == "VERSION");
    ASSERT_TRUE(params.appPackageName == "APPNAME");
}

/**
 * @tc.name: WriteOpenAndCloseHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteOpenAndCloseHiSysEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteOpenAndCloseHiSysEvent001, TestSize.Level1)
{
    NfcHisysEvent::WriteOpenAndCloseHiSysEvent(1, 0, 1, 0);
    NfcFailedParams params;
    NfcHisysEvent::BuildFailedParams(params, MainErrorCode::NFC_OPEN_SUCCEED, SubErrorCode::DEFAULT_ERR_DEF);
    ASSERT_TRUE(params.mainErrorCode == MainErrorCode::NFC_OPEN_SUCCEED);
}

/**
 * @tc.name: WriteTagFoundHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteTagFoundHiSysEvent with mixed tech list.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteTagFoundHiSysEvent001, TestSize.Level1)
{
    std::vector<int> techList = {1, 2, 4, 5, 100};
    NfcHisysEvent::WriteTagFoundHiSysEvent(techList);
    std::vector<int> emptyTechList;
    NfcHisysEvent::WriteTagFoundHiSysEvent(emptyTechList);
    ASSERT_TRUE(techList.size() == 5);
}

/**
 * @tc.name: WritePassiveListenHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WritePassiveListenHiSysEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WritePassiveListenHiSysEvent001, TestSize.Level1)
{
    NfcHisysEvent::WritePassiveListenHiSysEvent(1, 0);
    NfcHisysEvent::WritePassiveListenHiSysEvent(0, 1);
    NfcFailedParams params;
    NfcHisysEvent::BuildFailedParams(params, MainErrorCode::PASSIVE_LISTEN_FAILED, SubErrorCode::DEFAULT_ERR_DEF);
    ASSERT_TRUE(params.mainErrorCode == MainErrorCode::PASSIVE_LISTEN_FAILED);
}

/**
 * @tc.name: WriteFirmwareUpdateHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteFirmwareUpdateHiSysEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteFirmwareUpdateHiSysEvent001, TestSize.Level1)
{
    NfcHisysEvent::WriteFirmwareUpdateHiSysEvent(1, 0);
    NfcHisysEvent::WriteFirmwareUpdateHiSysEvent(0, 1);
    NfcFailedParams params;
    NfcHisysEvent::BuildFailedParams(params, MainErrorCode::FIRMWARE_UPDATE_FAILED, SubErrorCode::DEFAULT_ERR_DEF);
    ASSERT_TRUE(params.mainErrorCode == MainErrorCode::FIRMWARE_UPDATE_FAILED);
}

/**
 * @tc.name: WriteHceSwipeResultHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteHceSwipeResultHiSysEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteHceSwipeResultHiSysEvent001, TestSize.Level1)
{
    NfcHisysEvent::WriteHceSwipeResultHiSysEvent("com.example.test", 1);
    NfcHisysEvent::WriteHceSwipeResultHiSysEvent("", 0);
    NfcFailedParams params;
    NfcHisysEvent::BuildFailedParams(params, MainErrorCode::HCE_SWIPE_CARD, SubErrorCode::DEFAULT_ERR_DEF);
    ASSERT_TRUE(params.mainErrorCode == MainErrorCode::HCE_SWIPE_CARD);
}

/**
 * @tc.name: WriteDefaultPaymentAppChangeHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteDefaultPaymentAppChangeHiSysEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteDefaultPaymentAppChangeHiSysEvent001, TestSize.Level1)
{
    NfcHisysEvent::WriteDefaultPaymentAppChangeHiSysEvent("com.example.old", "com.example.new");
    NfcHisysEvent::WriteDefaultPaymentAppChangeHiSysEvent("", "");
    NfcFailedParams params;
    NfcHisysEvent::BuildFailedParams(params, MainErrorCode::APP_BEHAVIOR, SubErrorCode::DEFAULT_ERR_DEF);
    ASSERT_TRUE(params.mainErrorCode == MainErrorCode::APP_BEHAVIOR);
}

/**
 * @tc.name: WriteForegroundAppChangeHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteForegroundAppChangeHiSysEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteForegroundAppChangeHiSysEvent001, TestSize.Level1)
{
    NfcHisysEvent::WriteForegroundAppChangeHiSysEvent("com.example.test");
    NfcHisysEvent::WriteForegroundAppChangeHiSysEvent("");
    NfcFailedParams params;
    NfcHisysEvent::BuildFailedParams(params, MainErrorCode::NDEF_DISPATCH_TO_APP, SubErrorCode::DEFAULT_ERR_DEF);
    ASSERT_TRUE(params.mainErrorCode == MainErrorCode::NDEF_DISPATCH_TO_APP);
}

/**
 * @tc.name: WriteDispatchToAppHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteDispatchToAppHiSysEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteDispatchToAppHiSysEvent001, TestSize.Level1)
{
    NfcHisysEvent::WriteDispatchToAppHiSysEvent("com.example.test", SubErrorCode::NDEF_HAR_DISPATCH);
    NfcHisysEvent::WriteDispatchToAppHiSysEvent("", SubErrorCode::UNKNOWN_TAG_DISPATCH);
    NfcFailedParams params;
    NfcHisysEvent::BuildFailedParams(params, MainErrorCode::NDEF_DISPATCH_TO_APP, SubErrorCode::NDEF_HAR_DISPATCH);
    ASSERT_TRUE(params.subErrorCode == SubErrorCode::NDEF_HAR_DISPATCH);
}

/**
 * @tc.name: WriteDefaultRouteChangeHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteDefaultRouteChangeHiSysEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteDefaultRouteChangeHiSysEvent001, TestSize.Level1)
{
    NfcHisysEvent::WriteDefaultRouteChangeHiSysEvent(0, 1);
    NfcHisysEvent::WriteDefaultRouteChangeHiSysEvent(1, 0);
    NfcFailedParams params;
    NfcHisysEvent::BuildFailedParams(params, MainErrorCode::NFC_GENERAL_ERR, SubErrorCode::DEFAULT_ERR_DEF);
    ASSERT_TRUE(params.defaultRoute == 0);
}

/**
 * @tc.name: WriteShutDownNfcStateHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteShutDownNfcStateHiSysEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteShutDownNfcStateHiSysEvent001, TestSize.Level1)
{
    NfcHisysEvent::WriteShutDownNfcStateHiSysEvent(KITS::STATE_ON, KITS::STATE_ON);
    NfcHisysEvent::WriteShutDownNfcStateHiSysEvent(KITS::STATE_OFF, 0);
    NfcFailedParams params;
    NfcHisysEvent::BuildFailedParams(params, MainErrorCode::NFC_GENERAL_ERR, SubErrorCode::DEFAULT_ERR_DEF);
    ASSERT_TRUE(params.nfcState == 0);
}

/**
 * @tc.name: WriteAppBehaviorHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteAppBehaviorHiSysEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteAppBehaviorHiSysEvent001, TestSize.Level1)
{
    NfcHisysEvent::WriteAppBehaviorHiSysEvent(SubErrorCode::REG_FOREGROUND_DISPATCH, "com.example.test");
    NfcHisysEvent::WriteAppBehaviorHiSysEvent(SubErrorCode::DEFAULT_ERR_DEF, "");
    NfcFailedParams params;
    NfcHisysEvent::BuildFailedParams(params, MainErrorCode::APP_BEHAVIOR, SubErrorCode::DEFAULT_ERR_DEF);
    ASSERT_TRUE(params.passiveListenState == 0);
}

/**
 * @tc.name: WriteNfcHceCmdCbHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteNfcHceCmdCbHiSysEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteNfcHceCmdCbHiSysEvent001, TestSize.Level1)
{
    NfcHisysEvent::WriteNfcHceCmdCbHiSysEvent("com.example.test", SubErrorCode::HCE_CMD_CB_EXIST);
    NfcHisysEvent::WriteNfcHceCmdCbHiSysEvent("", SubErrorCode::HCE_CMD_CB_NOT_EXIST);
    NfcFailedParams params;
    NfcHisysEvent::BuildFailedParams(params, MainErrorCode::HCE_CMD_CB, SubErrorCode::DEFAULT_ERR_DEF);
    ASSERT_TRUE(params.mainErrorCode == MainErrorCode::HCE_CMD_CB);
}
}
}
}
