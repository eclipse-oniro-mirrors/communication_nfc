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

#include "inci_ce_interface.h"
#include "nci_ce_impl_default.h"
#include "nfc_sdk_common.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class NciCeImplDefaultTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void NciCeImplDefaultTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NciCeImplDefaultTest." << std::endl;
}

void NciCeImplDefaultTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NciCeImplDefaultTest." << std::endl;
}

void NciCeImplDefaultTest::SetUp()
{
    std::cout << " SetUp NciCeImplDefaultTest." << std::endl;
}

void NciCeImplDefaultTest::TearDown()
{
    std::cout << " TearDown NciCeImplDefaultTest." << std::endl;
}

/**
 * @tc.name: GetSimVendorBundleName001
 * @tc.desc: Test NciCeImplDefault GetSimVendorBundleName return empty bundle name.
 * @tc.type: FUNC
 */
HWTEST_F(NciCeImplDefaultTest, GetSimVendorBundleName001, TestSize.Level1)
{
    NCI::NciCeImplDefault nciCeImplDefault;
    std::string bundleName = nciCeImplDefault.GetSimVendorBundleName();
    ASSERT_TRUE(bundleName == "");
}

/**
 * @tc.name: NotifyDefaultPaymentType001
 * @tc.desc: Test NciCeImplDefault NotifyDefaultPaymentType.
 * @tc.type: FUNC
 */
HWTEST_F(NciCeImplDefaultTest, NotifyDefaultPaymentType001, TestSize.Level1)
{
    NCI::NciCeImplDefault nciCeImplDefault;
    nciCeImplDefault.NotifyDefaultPaymentType(static_cast<int>(KITS::DefaultPaymentType::TYPE_HCE));
    ASSERT_TRUE(&nciCeImplDefault != nullptr);
}

/**
 * @tc.name: SetCeHostListener001
 * @tc.desc: Test NciCeImplDefault SetCeHostListener with nullptr listener.
 * @tc.type: FUNC
 */
HWTEST_F(NciCeImplDefaultTest, SetCeHostListener001, TestSize.Level1)
{
    NCI::NciCeImplDefault nciCeImplDefault;
    nciCeImplDefault.SetCeHostListener(nullptr);
    ASSERT_TRUE(&nciCeImplDefault != nullptr);
}
}
}
}
