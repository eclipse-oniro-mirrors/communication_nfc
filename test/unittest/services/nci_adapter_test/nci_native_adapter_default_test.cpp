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

#include "inci_native_interface.h"
#include "nci_ce_impl_default.h"
#include "nci_native_adapter_default.h"
#include "nci_nfcc_impl_default.h"
#include "nci_tag_impl_default.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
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
 * @tc.name: GetNciCeInterface001
 * @tc.desc: Test NciNativeAdapterDefault GetNciCeInterface create default ce impl.
 * @tc.type: FUNC
 */
HWTEST_F(NciNativeAdapterDefaultTest, GetNciCeInterface001, TestSize.Level1)
{
    NCI::NciNativeAdapterDefault adapter;
    std::shared_ptr<NCI::INciCeInterface> nciCeInterface = adapter.GetNciCeInterface();
    ASSERT_TRUE(nciCeInterface != nullptr);
    std::shared_ptr<NCI::NciCeImplDefault> nciCeImplDefault =
        std::dynamic_pointer_cast<NCI::NciCeImplDefault>(nciCeInterface);
    ASSERT_TRUE(nciCeImplDefault != nullptr);
}

/**
 * @tc.name: GetNciNfccInterface001
 * @tc.desc: Test NciNativeAdapterDefault GetNciNfccInterface create default nfcc impl.
 * @tc.type: FUNC
 */
HWTEST_F(NciNativeAdapterDefaultTest, GetNciNfccInterface001, TestSize.Level1)
{
    NCI::NciNativeAdapterDefault adapter;
    std::shared_ptr<NCI::INciNfccInterface> nciNfccInterface = adapter.GetNciNfccInterface();
    ASSERT_TRUE(nciNfccInterface != nullptr);
    std::shared_ptr<NCI::NciNfccImplDefault> nciNfccImplDefault =
        std::dynamic_pointer_cast<NCI::NciNfccImplDefault>(nciNfccInterface);
    ASSERT_TRUE(nciNfccImplDefault != nullptr);
}

/**
 * @tc.name: GetNciTagInterface001
 * @tc.desc: Test NciNativeAdapterDefault GetNciTagInterface create default tag impl.
 * @tc.type: FUNC
 */
HWTEST_F(NciNativeAdapterDefaultTest, GetNciTagInterface001, TestSize.Level1)
{
    NCI::NciNativeAdapterDefault adapter;
    std::shared_ptr<NCI::INciTagInterface> nciTagInterface = adapter.GetNciTagInterface();
    ASSERT_TRUE(nciTagInterface != nullptr);
    std::shared_ptr<NCI::NciTagImplDefault> nciTagImplDefault =
        std::dynamic_pointer_cast<NCI::NciTagImplDefault>(nciTagInterface);
    ASSERT_TRUE(nciTagImplDefault != nullptr);
}

/**
 * @tc.name: NewInstanceEachCall001
 * @tc.desc: Test NciNativeAdapterDefault create new instance on each call.
 * @tc.type: FUNC
 */
HWTEST_F(NciNativeAdapterDefaultTest, NewInstanceEachCall001, TestSize.Level1)
{
    NCI::NciNativeAdapterDefault adapter;
    std::shared_ptr<NCI::INciCeInterface> nciCeInterfaceFirst = adapter.GetNciCeInterface();
    std::shared_ptr<NCI::INciCeInterface> nciCeInterfaceSecond = adapter.GetNciCeInterface();
    ASSERT_TRUE(nciCeInterfaceFirst != nciCeInterfaceSecond);
    std::shared_ptr<NCI::INciNfccInterface> nciNfccInterfaceFirst = adapter.GetNciNfccInterface();
    std::shared_ptr<NCI::INciNfccInterface> nciNfccInterfaceSecond = adapter.GetNciNfccInterface();
    ASSERT_TRUE(nciNfccInterfaceFirst != nciNfccInterfaceSecond);
    std::shared_ptr<NCI::INciTagInterface> nciTagInterfaceFirst = adapter.GetNciTagInterface();
    std::shared_ptr<NCI::INciTagInterface> nciTagInterfaceSecond = adapter.GetNciTagInterface();
    ASSERT_TRUE(nciTagInterfaceFirst != nciTagInterfaceSecond);
}

/**
 * @tc.name: ThroughBasePointer001
 * @tc.desc: Test NciNativeAdapterDefault interfaces through INciNativeInterface pointer.
 * @tc.type: FUNC
 */
HWTEST_F(NciNativeAdapterDefaultTest, ThroughBasePointer001, TestSize.Level1)
{
    std::shared_ptr<NCI::INciNativeInterface> nativeInterface = std::make_shared<NCI::NciNativeAdapterDefault>();
    ASSERT_TRUE(nativeInterface->GetNciCeInterface() != nullptr);
    ASSERT_TRUE(nativeInterface->GetNciNfccInterface() != nullptr);
    ASSERT_TRUE(nativeInterface->GetNciTagInterface() != nullptr);
}
}
}
}
