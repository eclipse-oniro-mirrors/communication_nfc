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
#include <memory>
#include <string>

#include "nci_ce_impl_default.h"
#include "nfcc_nci_adapter.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC::NCI;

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
 * @tc.desc: Test NciCeImplDefault GetSimVendorBundleName returns empty default.
 * @tc.type: FUNC
 */
HWTEST_F(NciCeImplDefaultTest, GetSimVendorBundleName001, TestSize.Level1)
{
    NciCeImplDefault impl;
    ASSERT_TRUE(impl.GetSimVendorBundleName() == "");
}

/**
 * @tc.name: CommitRouting001
 * @tc.desc: Test NciCeImplDefault CommitRouting keeps RF state when RF is disabled.
 * @tc.type: FUNC
 */
HWTEST_F(NciCeImplDefaultTest, CommitRouting001, TestSize.Level1)
{
    NciCeImplDefault impl;
    bool rfBefore = NfccNciAdapter::GetInstance().IsRfEbabled();
    impl.CommitRouting();
    ASSERT_TRUE(NfccNciAdapter::GetInstance().IsRfEbabled() == rfBefore);
}

/**
 * @tc.name: Wrappers001
 * @tc.desc: Test NciCeImplDefault wrapper APIs delegate without error.
 * @tc.type: FUNC
 */
HWTEST_F(NciCeImplDefaultTest, Wrappers001, TestSize.Level1)
{
    NciCeImplDefault impl;
    impl.SetCeHostListener(std::weak_ptr<INciCeInterface::ICeHostListener>());
    impl.ComputeRoutingParams(0);
    std::string rawFrame = "00a40400";
    impl.SendRawFrame(rawFrame);
    impl.AddAidRouting("A000000001", 0, 0, 0);
    impl.ClearAidTable();
    impl.NotifyDefaultPaymentType(0);
    ASSERT_TRUE(impl.GetSimVendorBundleName() == "");
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
