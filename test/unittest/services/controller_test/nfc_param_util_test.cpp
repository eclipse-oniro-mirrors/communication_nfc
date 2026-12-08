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

#include "nfc_param_util.h"
#include "nfc_sdk_common.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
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
 * @tc.name: UpdateNfcStateToParam001
 * @tc.desc: Test NfcParamUtil UpdateNfcStateToParam with illegal state and valid state.
 * @tc.type: FUNC
 */
HWTEST_F(NfcParamUtilTest, UpdateNfcStateToParam001, TestSize.Level1)
{
    NfcParamUtil::UpdateNfcStateToParam(99);
    NfcParamUtil::SetNfcParamStr(NFC_SWITCH_STATE_PARAM_NAME, "1");
    NfcParamUtil::UpdateNfcStateToParam(KITS::STATE_ON);
    ASSERT_TRUE(NfcParamUtil::GetNfcParamStr(NFC_SWITCH_STATE_PARAM_NAME) == "3");
}

/**
 * @tc.name: GetNfcStateFromParam001
 * @tc.desc: Test NfcParamUtil GetNfcStateFromParam parse state from param.
 * @tc.type: FUNC
 */
HWTEST_F(NfcParamUtilTest, GetNfcStateFromParam001, TestSize.Level1)
{
    NfcParamUtil::SetNfcParamStr(NFC_SWITCH_STATE_PARAM_NAME, "3");
    int nfcState = NfcParamUtil::GetNfcStateFromParam();
    ASSERT_TRUE(nfcState == KITS::STATE_ON);
}

/**
 * @tc.name: SetNfcParamStr001
 * @tc.desc: Test NfcParamUtil SetNfcParamStr and GetNfcParamStr roundtrip.
 * @tc.type: FUNC
 */
HWTEST_F(NfcParamUtilTest, SetNfcParamStr001, TestSize.Level1)
{
    NfcParamUtil::SetNfcParamStr("persist.nfc.unittest.param", "test_value");
    std::string value = NfcParamUtil::GetNfcParamStr("persist.nfc.unittest.param");
    ASSERT_TRUE(value == "test_value");
}

/**
 * @tc.name: GetNfcParamStr001
 * @tc.desc: Test NfcParamUtil GetNfcParamStr with nonexistent param.
 * @tc.type: FUNC
 */
HWTEST_F(NfcParamUtilTest, GetNfcParamStr001, TestSize.Level1)
{
    std::string value = NfcParamUtil::GetNfcParamStr("persist.nfc.unittest.nonexistent");
    ASSERT_TRUE(value == "");
}
}
}
}
