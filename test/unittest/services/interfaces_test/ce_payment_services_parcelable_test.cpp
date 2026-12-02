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
#include <vector>

#include "ability_info.h"
#include "ce_payment_services_parcelable.h"
#include "message_parcel.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC::KITS;
using AppExecFwk::AbilityInfo;

namespace {
const uint32_t MAX_PAYMENT_APP_NUM = 100;
const char *TEST_BUNDLE_NAME = "test.Bundle";
const char *TEST_ABILITY_NAME = "test.Ability";

AbilityInfo BuildAbility()
{
    AbilityInfo ability;
    ability.bundleName = TEST_BUNDLE_NAME;
    ability.name = TEST_ABILITY_NAME;
    return ability;
}
} // namespace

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
 * @tc.desc: Test Marshalling with empty payment list, hits empty list branch.
 * @tc.type: FUNC
 */
HWTEST_F(CePaymentServicesParcelableTest, Marshalling001, TestSize.Level1)
{
    CePaymentServicesParcelable parcelable;
    MessageParcel parcel;
    ASSERT_TRUE(parcelable.Marshalling(parcel));
    ASSERT_TRUE(parcelable.paymentAbilityInfos.size() == 0);
}

/**
 * @tc.name: Marshalling002
 * @tc.desc: Test Marshalling with one payment ability, hits ability marshalling branch.
 * @tc.type: FUNC
 */
HWTEST_F(CePaymentServicesParcelableTest, Marshalling002, TestSize.Level1)
{
    CePaymentServicesParcelable parcelable;
    parcelable.paymentAbilityInfos.push_back(BuildAbility());
    MessageParcel parcel;
    ASSERT_TRUE(parcelable.Marshalling(parcel));
    ASSERT_TRUE(parcelable.paymentAbilityInfos.size() == 1);
}

/**
 * @tc.name: Unmarshalling001
 * @tc.desc: Test Unmarshalling when app list length reaches the max, hits invalid length branch.
 * @tc.type: FUNC
 */
HWTEST_F(CePaymentServicesParcelableTest, Unmarshalling001, TestSize.Level1)
{
    MessageParcel parcel;
    parcel.WriteUint32(MAX_PAYMENT_APP_NUM);
    parcel.RewindRead(0);
    CePaymentServicesParcelable *result = CePaymentServicesParcelable::Unmarshalling(parcel);
    ASSERT_TRUE(result == nullptr);
}

/**
 * @tc.name: Unmarshalling002
 * @tc.desc: Test Unmarshalling with zero app length, hits valid length branch.
 * @tc.type: FUNC
 */
HWTEST_F(CePaymentServicesParcelableTest, Unmarshalling002, TestSize.Level1)
{
    MessageParcel parcel;
    parcel.WriteUint32(0);
    parcel.RewindRead(0);
    CePaymentServicesParcelable *result = CePaymentServicesParcelable::Unmarshalling(parcel);
    ASSERT_TRUE(result != nullptr);
    ASSERT_TRUE(result->paymentAbilityInfos.size() == 0);
    delete result;
}

/**
 * @tc.name: Unmarshalling003
 * @tc.desc: Test Unmarshalling round trip with one payment ability, hits ability unmarshalling branch.
 * @tc.type: FUNC
 */
HWTEST_F(CePaymentServicesParcelableTest, Unmarshalling003, TestSize.Level1)
{
    CePaymentServicesParcelable origin;
    origin.paymentAbilityInfos.push_back(BuildAbility());
    MessageParcel parcel;
    ASSERT_TRUE(origin.Marshalling(parcel));
    parcel.RewindRead(0);
    CePaymentServicesParcelable *result = CePaymentServicesParcelable::Unmarshalling(parcel);
    ASSERT_TRUE(result != nullptr);
    ASSERT_TRUE(result->paymentAbilityInfos.size() == 1);
    ASSERT_TRUE(result->paymentAbilityInfos[0].bundleName == TEST_BUNDLE_NAME);
    delete result;
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
