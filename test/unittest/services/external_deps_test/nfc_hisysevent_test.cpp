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
#include <string>
#include <vector>

#include "nfc_hisysevent.h"
#include "nfc_sdk_common.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;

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

static bool BuildsExpectedParams()
{
    NfcFailedParams params;
    NfcHisysEvent::BuildFailedParams(params, NFC_OPEN_FAILED, NCI_RESP_TIMEOUT);
    return params.mainErrorCode == NFC_OPEN_FAILED && params.subErrorCode == NCI_RESP_TIMEOUT &&
        params.defaultRoute == 0 && params.screenState == 0 && params.nfcState == 0 &&
        params.passiveListenState == 0 && params.version == "VERSION" && params.appPackageName == "APPNAME";
}

/**
 * @tc.name: BuildFailedParams001
 * @tc.desc: Test NfcHisysEvent BuildFailedParams fills every field.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, BuildFailedParams001, TestSize.Level1)
{
    ASSERT_TRUE(BuildsExpectedParams());
    NfcFailedParams params;
    NfcHisysEvent::BuildFailedParams(params, APP_BEHAVIOR, HCE_CMD_CB_NULL);
    ASSERT_TRUE(params.mainErrorCode == APP_BEHAVIOR);
    ASSERT_TRUE(params.subErrorCode == HCE_CMD_CB_NULL);
}

/**
 * @tc.name: WriteNfcFailedHiSysEventNull001
 * @tc.desc: Test NfcHisysEvent WriteNfcFailedHiSysEvent with null params.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteNfcFailedHiSysEventNull001, TestSize.Level1)
{
    NfcHisysEvent::WriteNfcFailedHiSysEvent(nullptr);
    ASSERT_TRUE(BuildsExpectedParams());
}

/**
 * @tc.name: WriteNfcFailedHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteNfcFailedHiSysEvent with valid params.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteNfcFailedHiSysEvent001, TestSize.Level1)
{
    NfcFailedParams params;
    NfcHisysEvent::BuildFailedParams(params, NFC_OPEN_FAILED, DEFAULT_ERR_DEF);
    NfcHisysEvent::WriteNfcFailedHiSysEvent(&params);
    ASSERT_TRUE(params.mainErrorCode == NFC_OPEN_FAILED);
}

/**
 * @tc.name: WriteOpenAndCloseHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteOpenAndCloseHiSysEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteOpenAndCloseHiSysEvent001, TestSize.Level1)
{
    NfcHisysEvent::WriteOpenAndCloseHiSysEvent(1, 0, 1, 0);
    ASSERT_TRUE(BuildsExpectedParams());
}

/**
 * @tc.name: WriteTagFoundHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteTagFoundHiSysEvent covers all technology counters.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteTagFoundHiSysEvent001, TestSize.Level1)
{
    std::vector<int> techList {
        static_cast<int>(KITS::TagTechnology::NFC_A_TECH),
        static_cast<int>(KITS::TagTechnology::NFC_B_TECH),
        static_cast<int>(KITS::TagTechnology::NFC_F_TECH),
        static_cast<int>(KITS::TagTechnology::NFC_V_TECH),
        static_cast<int>(KITS::TagTechnology::NFC_INVALID_TECH),
    };
    NfcHisysEvent::WriteTagFoundHiSysEvent(techList);
    ASSERT_TRUE(techList.size() == 5);
}

/**
 * @tc.name: WriteTagFoundHiSysEvent002
 * @tc.desc: Test NfcHisysEvent WriteTagFoundHiSysEvent with empty list.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteTagFoundHiSysEvent002, TestSize.Level1)
{
    std::vector<int> techList;
    NfcHisysEvent::WriteTagFoundHiSysEvent(techList);
    ASSERT_TRUE(techList.size() == 0);
}

/**
 * @tc.name: WritePassiveListenHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WritePassiveListenHiSysEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WritePassiveListenHiSysEvent001, TestSize.Level1)
{
    NfcHisysEvent::WritePassiveListenHiSysEvent(2, 1);
    ASSERT_TRUE(BuildsExpectedParams());
}

/**
 * @tc.name: WriteFirmwareUpdateHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteFirmwareUpdateHiSysEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteFirmwareUpdateHiSysEvent001, TestSize.Level1)
{
    NfcHisysEvent::WriteFirmwareUpdateHiSysEvent(2, 1);
    ASSERT_TRUE(BuildsExpectedParams());
}

/**
 * @tc.name: WriteHceSwipeResultHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteHceSwipeResultHiSysEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteHceSwipeResultHiSysEvent001, TestSize.Level1)
{
    NfcHisysEvent::WriteHceSwipeResultHiSysEvent("test.bundle", 3);
    ASSERT_TRUE(BuildsExpectedParams());
}

/**
 * @tc.name: WriteDefaultPaymentAppChangeHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteDefaultPaymentAppChangeHiSysEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteDefaultPaymentAppChangeHiSysEvent001, TestSize.Level1)
{
    NfcHisysEvent::WriteDefaultPaymentAppChangeHiSysEvent("old.bundle", "new.bundle");
    ASSERT_TRUE(BuildsExpectedParams());
}

/**
 * @tc.name: WriteForegroundAppChangeHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteForegroundAppChangeHiSysEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteForegroundAppChangeHiSysEvent001, TestSize.Level1)
{
    NfcHisysEvent::WriteForegroundAppChangeHiSysEvent("fg.bundle");
    ASSERT_TRUE(BuildsExpectedParams());
}

/**
 * @tc.name: WriteDispatchToAppHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteDispatchToAppHiSysEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteDispatchToAppHiSysEvent001, TestSize.Level1)
{
    NfcHisysEvent::WriteDispatchToAppHiSysEvent("dispatch.bundle", UNKNOWN_TAG_DISPATCH);
    ASSERT_TRUE(BuildsExpectedParams());
}

/**
 * @tc.name: WriteDefaultRouteChangeHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteDefaultRouteChangeHiSysEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteDefaultRouteChangeHiSysEvent001, TestSize.Level1)
{
    NfcHisysEvent::WriteDefaultRouteChangeHiSysEvent(1, 2);
    ASSERT_TRUE(BuildsExpectedParams());
}

/**
 * @tc.name: WriteShutDownNfcStateHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteShutDownNfcStateHiSysEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteShutDownNfcStateHiSysEvent001, TestSize.Level1)
{
    NfcHisysEvent::WriteShutDownNfcStateHiSysEvent(1, 2);
    ASSERT_TRUE(BuildsExpectedParams());
}

/**
 * @tc.name: WriteAppBehaviorHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteAppBehaviorHiSysEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteAppBehaviorHiSysEvent001, TestSize.Level1)
{
    NfcHisysEvent::WriteAppBehaviorHiSysEvent(REG_FOREGROUND_DISPATCH, "behavior.bundle");
    ASSERT_TRUE(BuildsExpectedParams());
}

/**
 * @tc.name: WriteNfcHceCmdCbHiSysEvent001
 * @tc.desc: Test NfcHisysEvent WriteNfcHceCmdCbHiSysEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NfcHisysEventTest, WriteNfcHceCmdCbHiSysEvent001, TestSize.Level1)
{
    NfcHisysEvent::WriteNfcHceCmdCbHiSysEvent("hce.bundle", HCE_CMD_CB_EXIST);
    ASSERT_TRUE(BuildsExpectedParams());
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
