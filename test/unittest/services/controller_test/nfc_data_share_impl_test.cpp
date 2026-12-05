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
#define private public
#define protected public

#include <gtest/gtest.h>
#include <thread>

#include "nfc_data_share_impl.h"
#include "uri.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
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
 * @tc.name: GetInstance001
 * @tc.desc: Test NfcDataShareImpl GetInstance return same singleton.
 * @tc.type: FUNC
 */
HWTEST_F(NfcDataShareImplTest, GetInstance001, TestSize.Level1)
{
    std::shared_ptr<NfcDataShareImpl> instance = NfcDataShareImpl::GetInstance();
    std::shared_ptr<NfcDataShareImpl> instance2 = NfcDataShareImpl::GetInstance();
    ASSERT_TRUE(instance == instance2);
}

/**
 * @tc.name: CreateDataShareHelper001
 * @tc.desc: Test NfcDataShareImpl CreateDataShareHelper init remote object.
 * @tc.type: FUNC
 */
HWTEST_F(NfcDataShareImplTest, CreateDataShareHelper001, TestSize.Level1)
{
    std::shared_ptr<NfcDataShareImpl> instance = NfcDataShareImpl::GetInstance();
    std::shared_ptr<DataShare::DataShareHelper> dataShareHelper = instance->CreateDataShareHelper();
    ASSERT_TRUE(instance->remoteObj_ != nullptr);
}

/**
 * @tc.name: GetValue001
 * @tc.desc: Test NfcDataShareImpl GetValue with nonexistent column.
 * @tc.type: FUNC
 */
HWTEST_F(NfcDataShareImplTest, GetValue001, TestSize.Level1)
{
    std::shared_ptr<NfcDataShareImpl> instance = NfcDataShareImpl::GetInstance();
    Uri uri("datashare://nfc.unittest/nonexistent");
    int32_t value = 0;
    KITS::ErrorCode errCode = instance->GetValue(uri, "unittest_nonexistent_key", value);
    ASSERT_TRUE(errCode == KITS::ERR_NFC_DATABASE_NULL);
}

/**
 * @tc.name: SetValue001
 * @tc.desc: Test NfcDataShareImpl SetValue with nonexistent column.
 * @tc.type: FUNC
 */
HWTEST_F(NfcDataShareImplTest, SetValue001, TestSize.Level1)
{
    std::shared_ptr<NfcDataShareImpl> instance = NfcDataShareImpl::GetInstance();
    Uri uri("datashare://nfc.unittest/nonexistent");
    int value = 1;
    KITS::ErrorCode errCode = instance->SetValue(uri, "unittest_nonexistent_key", value);
    ASSERT_TRUE(errCode == KITS::ERR_NFC_DATABASE_NULL);
}
}
}
}
