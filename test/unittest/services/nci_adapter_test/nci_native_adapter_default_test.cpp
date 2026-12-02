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

#include "nci_native_adapter_default.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC::NCI;

class NciNativeAdapterDefaultTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void NciNativeAdapterDefaultTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NciNativeAdapterDefaultTest." << std::endl;
}

void NciNativeAdapterDefaultTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NciNativeAdapterDefaultTest." << std::endl;
}

void NciNativeAdapterDefaultTest::SetUp()
{
    std::cout << " SetUp NciNativeAdapterDefaultTest." << std::endl;
}

void NciNativeAdapterDefaultTest::TearDown()
{
    std::cout << " TearDown NciNativeAdapterDefaultTest." << std::endl;
}

/**
 * @tc.name: GetInterfaces001
 * @tc.desc: Test NciNativeAdapterDefault creates every native interface.
 * @tc.type: FUNC
 */
HWTEST_F(NciNativeAdapterDefaultTest, GetInterfaces001, TestSize.Level1)
{
    NciNativeAdapterDefault adapter;
    std::shared_ptr<INciCeInterface> ce = adapter.GetNciCeInterface();
    std::shared_ptr<INciNfccInterface> nfcc = adapter.GetNciNfccInterface();
    std::shared_ptr<INciTagInterface> tag = adapter.GetNciTagInterface();
    ASSERT_TRUE(ce != nullptr);
    ASSERT_TRUE(nfcc != nullptr);
    ASSERT_TRUE(tag != nullptr);
}

/**
 * @tc.name: GetInterfaces002
 * @tc.desc: Test NciNativeAdapterDefault returns a fresh instance on each call.
 * @tc.type: FUNC
 */
HWTEST_F(NciNativeAdapterDefaultTest, GetInterfaces002, TestSize.Level1)
{
    NciNativeAdapterDefault adapter;
    std::shared_ptr<INciCeInterface> ceFirst = adapter.GetNciCeInterface();
    std::shared_ptr<INciCeInterface> ceSecond = adapter.GetNciCeInterface();
    ASSERT_TRUE(ceFirst != ceSecond);
    std::shared_ptr<INciNfccInterface> nfccFirst = adapter.GetNciNfccInterface();
    std::shared_ptr<INciNfccInterface> nfccSecond = adapter.GetNciNfccInterface();
    ASSERT_TRUE(nfccFirst != nfccSecond);
    std::shared_ptr<INciTagInterface> tagFirst = adapter.GetNciTagInterface();
    std::shared_ptr<INciTagInterface> tagSecond = adapter.GetNciTagInterface();
    ASSERT_TRUE(tagFirst != tagSecond);
}

/**
 * @tc.name: ThroughBasePointer001
 * @tc.desc: Test NciNativeAdapterDefault works through the base interface pointer.
 * @tc.type: FUNC
 */
HWTEST_F(NciNativeAdapterDefaultTest, ThroughBasePointer001, TestSize.Level1)
{
    std::shared_ptr<INciNativeInterface> base = std::make_shared<NciNativeAdapterDefault>();
    ASSERT_TRUE(base->GetNciCeInterface() != nullptr);
    ASSERT_TRUE(base->GetNciNfccInterface() != nullptr);
    ASSERT_TRUE(base->GetNciTagInterface() != nullptr);
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
