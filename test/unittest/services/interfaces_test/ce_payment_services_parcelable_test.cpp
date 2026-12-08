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

#include "ce_payment_services_parcelable.h"
#include "message_parcel.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class CePaymentServicesParcelableTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void CePaymentServicesParcelableTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase CePaymentServicesParcelableTest." << std::endl;
}

void CePaymentServicesParcelableTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase CePaymentServicesParcelableTest." << std::endl;
}

void CePaymentServicesParcelableTest::SetUp()
{
    std::cout << " SetUp CePaymentServicesParcelableTest." << std::endl;
}

void CePaymentServicesParcelableTest::TearDown()
{
    std::cout << " TearDown CePaymentServicesParcelableTest." << std::endl;
}

/**
 * @tc.name: Marshalling001
 * @tc.desc: Test CePaymentServicesParcelable Marshalling with empty ability list.
 * @tc.type: FUNC
 */
HWTEST_F(CePaymentServicesParcelableTest, Marshalling001, TestSize.Level1)
{
    KITS::CePaymentServicesParcelable cePaymentServicesParcelable;
    MessageParcel parcel;
    bool ret = cePaymentServicesParcelable.Marshalling(parcel);
    ASSERT_TRUE(ret == true);
    ASSERT_TRUE(parcel.ReadUint32() == 0);
}

/**
 * @tc.name: Marshalling002
 * @tc.desc: Test CePaymentServicesParcelable Marshalling with one ability.
 * @tc.type: FUNC
 */
HWTEST_F(CePaymentServicesParcelableTest, Marshalling002, TestSize.Level1)
{
    KITS::CePaymentServicesParcelable cePaymentServicesParcelable;
    AppExecFwk::AbilityInfo abilityInfo;
    cePaymentServicesParcelable.paymentAbilityInfos.push_back(abilityInfo);
    MessageParcel parcel;
    bool ret = cePaymentServicesParcelable.Marshalling(parcel);
    ASSERT_TRUE(ret == true);
    ASSERT_TRUE(parcel.ReadUint32() == 1);
}

/**
 * @tc.name: Unmarshalling001
 * @tc.desc: Test CePaymentServicesParcelable Unmarshalling with empty ability list.
 * @tc.type: FUNC
 */
HWTEST_F(CePaymentServicesParcelableTest, Unmarshalling001, TestSize.Level1)
{
    MessageParcel parcel;
    parcel.WriteUint32(0);
    KITS::CePaymentServicesParcelable *cePaymentServicesParcelable =
        KITS::CePaymentServicesParcelable::Unmarshalling(parcel);
    ASSERT_TRUE(cePaymentServicesParcelable != nullptr);
    ASSERT_TRUE(cePaymentServicesParcelable->paymentAbilityInfos.empty() == true);
    delete cePaymentServicesParcelable;
    cePaymentServicesParcelable = nullptr;
}

/**
 * @tc.name: Unmarshalling002
 * @tc.desc: Test CePaymentServicesParcelable Unmarshalling with invalid length.
 * @tc.type: FUNC
 */
HWTEST_F(CePaymentServicesParcelableTest, Unmarshalling002, TestSize.Level1)
{
    MessageParcel parcel;
    parcel.WriteUint32(100);
    KITS::CePaymentServicesParcelable *cePaymentServicesParcelable =
        KITS::CePaymentServicesParcelable::Unmarshalling(parcel);
    ASSERT_TRUE(cePaymentServicesParcelable == nullptr);
}

/**
 * @tc.name: Unmarshalling003
 * @tc.desc: Test CePaymentServicesParcelable Unmarshalling with one valid ability.
 * @tc.type: FUNC
 */
HWTEST_F(CePaymentServicesParcelableTest, Unmarshalling003, TestSize.Level1)
{
    MessageParcel parcel;
    parcel.WriteUint32(1);
    AppExecFwk::AbilityInfo abilityInfo;
    abilityInfo.bundleName = "com.example.test";
    ASSERT_TRUE(abilityInfo.Marshalling(parcel) == true);
    KITS::CePaymentServicesParcelable *cePaymentServicesParcelable =
        KITS::CePaymentServicesParcelable::Unmarshalling(parcel);
    ASSERT_TRUE(cePaymentServicesParcelable != nullptr);
    ASSERT_TRUE(cePaymentServicesParcelable->paymentAbilityInfos.size() == 1);
    ASSERT_TRUE(cePaymentServicesParcelable->paymentAbilityInfos[0].bundleName == "com.example.test");
    delete cePaymentServicesParcelable;
    cePaymentServicesParcelable = nullptr;
}
}
}
}
