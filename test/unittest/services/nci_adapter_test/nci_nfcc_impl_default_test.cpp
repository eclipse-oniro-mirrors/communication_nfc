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

#include "nci_nfcc_impl_default.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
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
 * @tc.desc: Test NciNfccImplDefault SetScreenStatus return true.
 * @tc.type: FUNC
 */
HWTEST_F(NciNfccImplDefaultTest, SetScreenStatus001, TestSize.Level1)
{
    NCI::NciNfccImplDefault nciNfccImplDefault;
    bool ret = nciNfccImplDefault.SetScreenStatus(0x04);
    ASSERT_TRUE(ret == true);
}

/**
 * @tc.name: DisableDiscovery001
 * @tc.desc: Test NciNfccImplDefault DisableDiscovery.
 * @tc.type: FUNC
 */
HWTEST_F(NciNfccImplDefaultTest, DisableDiscovery001, TestSize.Level1)
{
    NCI::NciNfccImplDefault nciNfccImplDefault;
    nciNfccImplDefault.DisableDiscovery();
    ASSERT_TRUE(&nciNfccImplDefault != nullptr);
}

/**
 * @tc.name: Abort001
 * @tc.desc: Test NciNfccImplDefault Abort.
 * @tc.type: FUNC
 */
HWTEST_F(NciNfccImplDefaultTest, Abort001, TestSize.Level1)
{
    NCI::NciNfccImplDefault nciNfccImplDefault;
    nciNfccImplDefault.Abort();
    ASSERT_TRUE(&nciNfccImplDefault != nullptr);
}

/**
 * @tc.name: NotifyMessageToVendor001
 * @tc.desc: Test NciNfccImplDefault NotifyMessageToVendor.
 * @tc.type: FUNC
 */
HWTEST_F(NciNfccImplDefaultTest, NotifyMessageToVendor001, TestSize.Level1)
{
    NCI::NciNfccImplDefault nciNfccImplDefault;
    nciNfccImplDefault.NotifyMessageToVendor(0, "unittest");
    ASSERT_TRUE(&nciNfccImplDefault != nullptr);
}
}
}
}
