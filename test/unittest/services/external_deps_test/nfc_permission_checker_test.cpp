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

#include "nfc_permission_checker.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;

class NfcPermissionCheckerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void NfcPermissionCheckerTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NfcPermissionCheckerTest." << std::endl;
}

void NfcPermissionCheckerTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NfcPermissionCheckerTest." << std::endl;
}

void NfcPermissionCheckerTest::SetUp()
{
    std::cout << " SetUp NfcPermissionCheckerTest." << std::endl;
}

void NfcPermissionCheckerTest::TearDown()
{
    std::cout << " TearDown NfcPermissionCheckerTest." << std::endl;
}

/**
 * @tc.name: IsGrantedTag001
 * @tc.desc: Test NfcPermissionChecker IsGranted for tag permission.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPermissionCheckerTest, IsGrantedTag001, TestSize.Level1)
{
    ASSERT_TRUE(NfcPermissionChecker::IsGranted(TAG_PERM));
}

/**
 * @tc.name: IsGrantedCardEmulation001
 * @tc.desc: Test NfcPermissionChecker IsGranted for card emulation permission.
 * @tc.type: FUNC
 */
HWTEST_F(NfcPermissionCheckerTest, IsGrantedCardEmulation001, TestSize.Level1)
{
    ASSERT_TRUE(NfcPermissionChecker::IsGranted(CARD_EMU_PERM));
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
