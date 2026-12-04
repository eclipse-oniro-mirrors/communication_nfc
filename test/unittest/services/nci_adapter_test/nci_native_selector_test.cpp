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

#include "nci_native_selector.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class NciNativeSelectorTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void NciNativeSelectorTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NciNativeSelectorTest." << std::endl;
}

void NciNativeSelectorTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NciNativeSelectorTest." << std::endl;
}

void NciNativeSelectorTest::SetUp()
{
    std::cout << " SetUp NciNativeSelectorTest." << std::endl;
}

void NciNativeSelectorTest::TearDown()
{
    std::cout << " TearDown NciNativeSelectorTest." << std::endl;
}

/**
 * @tc.name: GetInstance001
 * @tc.desc: Test NciNativeSelector GetInstance return same singleton.
 * @tc.type: FUNC
 */
HWTEST_F(NciNativeSelectorTest, GetInstance001, TestSize.Level1)
{
    NCI::NciNativeSelector &instance = NCI::NciNativeSelector::GetInstance();
    NCI::NciNativeSelector &instance2 = NCI::NciNativeSelector::GetInstance();
    ASSERT_TRUE(&instance == &instance2);
}

/**
 * @tc.name: GetNciTagInterface001
 * @tc.desc: Test NciNativeSelector GetNciTagInterface return tag interface.
 * @tc.type: FUNC
 */
HWTEST_F(NciNativeSelectorTest, GetNciTagInterface001, TestSize.Level1)
{
    std::shared_ptr<NCI::INciTagInterface> nciTagInterface = NCI::NciNativeSelector::GetInstance().GetNciTagInterface();
    ASSERT_TRUE(nciTagInterface != nullptr);
}

/**
 * @tc.name: GetNciNfccInterface001
 * @tc.desc: Test NciNativeSelector GetNciNfccInterface return nfcc interface.
 * @tc.type: FUNC
 */
HWTEST_F(NciNativeSelectorTest, GetNciNfccInterface001, TestSize.Level1)
{
    std::shared_ptr<NCI::INciNfccInterface> nciNfccInterface =
        NCI::NciNativeSelector::GetInstance().GetNciNfccInterface();
    ASSERT_TRUE(nciNfccInterface != nullptr);
}

/**
 * @tc.name: GetNciCeInterface001
 * @tc.desc: Test NciNativeSelector GetNciCeInterface return ce interface.
 * @tc.type: FUNC
 */
HWTEST_F(NciNativeSelectorTest, GetNciCeInterface001, TestSize.Level1)
{
    std::shared_ptr<NCI::INciCeInterface> nciCeInterface = NCI::NciNativeSelector::GetInstance().GetNciCeInterface();
    ASSERT_TRUE(nciCeInterface != nullptr);
}
}
}
}
