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

#include "nfc_param_util.h"
#include "nfc_sdk_common.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;

class NfcParamUtilTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void NfcParamUtilTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NfcParamUtilTest." << std::endl;
}

void NfcParamUtilTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NfcParamUtilTest." << std::endl;
}

void NfcParamUtilTest::SetUp()
{
    std::cout << " SetUp NfcParamUtilTest." << std::endl;
}

void NfcParamUtilTest::TearDown()
{
    std::cout << " TearDown NfcParamUtilTest." << std::endl;
}

/**
 * @tc.name: UpdateNfcStateToParamOn001
 * @tc.desc: Test NfcParamUtil UpdateNfcStateToParam with STATE_ON then read back.
 * @tc.type: FUNC
 */
HWTEST_F(NfcParamUtilTest, UpdateNfcStateToParamOn001, TestSize.Level1)
{
    NfcParamUtil::UpdateNfcStateToParam(KITS::STATE_ON);
    ASSERT_TRUE(NfcParamUtil::GetNfcStateFromParam() == static_cast<int>(KITS::STATE_ON));
}

/**
 * @tc.name: UpdateNfcStateToParamOff001
 * @tc.desc: Test NfcParamUtil UpdateNfcStateToParam with STATE_OFF then read back.
 * @tc.type: FUNC
 */
HWTEST_F(NfcParamUtilTest, UpdateNfcStateToParamOff001, TestSize.Level1)
{
    NfcParamUtil::UpdateNfcStateToParam(KITS::STATE_OFF);
    ASSERT_TRUE(NfcParamUtil::GetNfcStateFromParam() == static_cast<int>(KITS::STATE_OFF));
}

/**
 * @tc.name: UpdateNfcStateToParamIllegal001
 * @tc.desc: Test NfcParamUtil UpdateNfcStateToParam with an illegal state keeps old value.
 * @tc.type: FUNC
 */
HWTEST_F(NfcParamUtilTest, UpdateNfcStateToParamIllegal001, TestSize.Level1)
{
    NfcParamUtil::UpdateNfcStateToParam(KITS::STATE_ON);
    NfcParamUtil::UpdateNfcStateToParam(0);
    ASSERT_TRUE(NfcParamUtil::GetNfcStateFromParam() == static_cast<int>(KITS::STATE_ON));
}

/**
 * @tc.name: GetNfcStateFromParamInvalidStr001
 * @tc.desc: Test NfcParamUtil GetNfcStateFromParam when the value is not numeric.
 * @tc.type: FUNC
 */
HWTEST_F(NfcParamUtilTest, GetNfcStateFromParamInvalidStr001, TestSize.Level1)
{
    NfcParamUtil::SetNfcParamStr(NFC_SWITCH_STATE_PARAM_NAME, "x");
    ASSERT_TRUE(NfcParamUtil::GetNfcStateFromParam() == 0);
    NfcParamUtil::UpdateNfcStateToParam(KITS::STATE_ON);
}

/**
 * @tc.name: GetNfcStateFromParamLongStr001
 * @tc.desc: Test NfcParamUtil GetNfcStateFromParam when the value length is not one.
 * @tc.type: FUNC
 */
HWTEST_F(NfcParamUtilTest, GetNfcStateFromParamLongStr001, TestSize.Level1)
{
    NfcParamUtil::SetNfcParamStr(NFC_SWITCH_STATE_PARAM_NAME, "10");
    ASSERT_TRUE(NfcParamUtil::GetNfcStateFromParam() == 0);
    NfcParamUtil::UpdateNfcStateToParam(KITS::STATE_ON);
}

/**
 * @tc.name: SetNfcParamStrAndGetNfcParamStr001
 * @tc.desc: Test NfcParamUtil SetNfcParamStr and GetNfcParamStr round trip.
 * @tc.type: FUNC
 */
HWTEST_F(NfcParamUtilTest, SetNfcParamStrAndGetNfcParamStr001, TestSize.Level1)
{
    NfcParamUtil::SetNfcParamStr("persist.nfc.dt.roundtrip", "value123");
    ASSERT_TRUE(NfcParamUtil::GetNfcParamStr("persist.nfc.dt.roundtrip") == "value123");
}

/**
 * @tc.name: GetNfcParamStrAbsent001
 * @tc.desc: Test NfcParamUtil GetNfcParamStr on an absent key returns empty string.
 * @tc.type: FUNC
 */
HWTEST_F(NfcParamUtilTest, GetNfcParamStrAbsent001, TestSize.Level1)
{
    ASSERT_TRUE(NfcParamUtil::GetNfcParamStr("persist.nfc.dt.absent") == "");
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
