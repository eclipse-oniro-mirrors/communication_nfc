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

#include "nfc_data_share_impl.h"
#include "nfc_sdk_common.h"
#include "uri.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;

namespace {
const char *NFC_DT_KEY = "settings.nfc.not_disturb";
const char *NFC_DT_URI =
    "datashare:///com.ohos.settingsdata/entry/settingsdata/SETTINGSDATA?Proxy=true&key=settings.nfc.not_disturb";
} // namespace

class NfcDataShareImplTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void NfcDataShareImplTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NfcDataShareImplTest." << std::endl;
}

void NfcDataShareImplTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NfcDataShareImplTest." << std::endl;
}

void NfcDataShareImplTest::SetUp()
{
    std::cout << " SetUp NfcDataShareImplTest." << std::endl;
}

void NfcDataShareImplTest::TearDown()
{
    std::cout << " TearDown NfcDataShareImplTest." << std::endl;
}

/**
 * @tc.name: SetValueAndGetValue001
 * @tc.desc: Test NfcDataShareImpl SetValue then GetValue round trip with value one.
 * @tc.type: FUNC
 */
HWTEST_F(NfcDataShareImplTest, SetValueAndGetValue001, TestSize.Level1)
{
    Uri uri(NFC_DT_URI);
    auto dataShare = NfcDataShareImpl::GetInstance();
    ASSERT_TRUE(dataShare != nullptr);
    int value = 1;
    ASSERT_TRUE(dataShare->SetValue(uri, NFC_DT_KEY, value) == KITS::ERR_NONE);
    int32_t got = 0;
    ASSERT_TRUE(dataShare->GetValue(uri, NFC_DT_KEY, got) == KITS::ERR_NONE);
    ASSERT_TRUE(got == 1);
}

/**
 * @tc.name: SetValueAndGetValueZero001
 * @tc.desc: Test NfcDataShareImpl SetValue then GetValue round trip with value zero.
 * @tc.type: FUNC
 */
HWTEST_F(NfcDataShareImplTest, SetValueAndGetValueZero001, TestSize.Level1)
{
    Uri uri(NFC_DT_URI);
    auto dataShare = NfcDataShareImpl::GetInstance();
    ASSERT_TRUE(dataShare != nullptr);
    int value = 0;
    ASSERT_TRUE(dataShare->SetValue(uri, NFC_DT_KEY, value) == KITS::ERR_NONE);
    int32_t got = -1;
    ASSERT_TRUE(dataShare->GetValue(uri, NFC_DT_KEY, got) == KITS::ERR_NONE);
    ASSERT_TRUE(got == 0);
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
