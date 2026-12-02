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
#include <cstdint>
#include <string>

#include "nci_nfcc_impl_default.h"
#include "nfcc_nci_adapter.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC::NCI;

class NciNfccImplDefaultTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void NciNfccImplDefaultTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NciNfccImplDefaultTest." << std::endl;
}

void NciNfccImplDefaultTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NciNfccImplDefaultTest." << std::endl;
}

void NciNfccImplDefaultTest::SetUp()
{
    std::cout << " SetUp NciNfccImplDefaultTest." << std::endl;
}

void NciNfccImplDefaultTest::TearDown()
{
    std::cout << " TearDown NciNfccImplDefaultTest." << std::endl;
}

/**
 * @tc.name: SetScreenStatus001
 * @tc.desc: Test NciNfccImplDefault SetScreenStatus always reports success.
 * @tc.type: FUNC
 */
HWTEST_F(NciNfccImplDefaultTest, SetScreenStatus001, TestSize.Level1)
{
    NciNfccImplDefault impl;
    ASSERT_TRUE(impl.SetScreenStatus(0x00));
    ASSERT_TRUE(impl.SetScreenStatus(0xFF));
}

/**
 * @tc.name: QueryVendorConfig001
 * @tc.desc: Test NciNfccImplDefault QueryVendorConfig returns false and keeps value.
 * @tc.type: FUNC
 */
HWTEST_F(NciNfccImplDefaultTest, QueryVendorConfig001, TestSize.Level1)
{
    NciNfccImplDefault impl;
    std::string value = "before";
    ASSERT_FALSE(impl.QueryVendorConfig(7, value));
    ASSERT_TRUE(value == "before");
    impl.NotifyMessageToVendor(7, "value");
    ASSERT_TRUE(value == "before");
}

/**
 * @tc.name: DiscoveryAndVersion001
 * @tc.desc: Test NciNfccImplDefault discovery wrappers and NCI version range.
 * @tc.type: FUNC
 */
HWTEST_F(NciNfccImplDefaultTest, DiscoveryAndVersion001, TestSize.Level1)
{
    NciNfccImplDefault impl;
    impl.EnableDiscovery(0x03, false, false, false);
    impl.DisableDiscovery();
    int version = impl.GetNciVersion();
    ASSERT_TRUE(version >= 0);
    ASSERT_TRUE(version <= 0xFF);
}

/**
 * @tc.name: Lifecycle001
 * @tc.desc: Test NciNfccImplDefault lifecycle wrappers delegate without crash.
 * @tc.type: FUNC
 */
HWTEST_F(NciNfccImplDefaultTest, Lifecycle001, TestSize.Level1)
{
    NciNfccImplDefault impl;
    impl.Initialize();
    impl.FactoryReset();
    impl.Shutdown();
    impl.Deinitialize();
    ASSERT_TRUE(impl.SetScreenStatus(0x00));
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
