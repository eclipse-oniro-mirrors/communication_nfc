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
#include <string>
#include <vector>

#include "element_name.h"
#include "message_parcel.h"
#include "nfc_sdk_common.h"
#include "start_hce_info_parcelable.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC::KITS;

namespace {
const char *TEST_BUNDLE_NAME = "test.Bundle";
const char *TEST_ABILITY_NAME = "test.Ability";
const char *TEST_DEVICE_ID = "device";
const char *TEST_MODULE_NAME = "module";
const char *TEST_AID_ONE = "A000000001";
const char *TEST_AID_TWO = "A000000002";

AppExecFwk::ElementName BuildElement()
{
    AppExecFwk::ElementName element;
    element.SetBundleName(TEST_BUNDLE_NAME);
    element.SetAbilityName(TEST_ABILITY_NAME);
    element.SetDeviceID(TEST_DEVICE_ID);
    element.SetModuleName(TEST_MODULE_NAME);
    return element;
}
} // namespace

class StartHceInfoParcelableTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void StartHceInfoParcelableTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase StartHceInfoParcelableTest." << std::endl;
}

void StartHceInfoParcelableTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase StartHceInfoParcelableTest." << std::endl;
}

void StartHceInfoParcelableTest::SetUp()
{
    std::cout << " SetUp StartHceInfoParcelableTest." << std::endl;
}

void StartHceInfoParcelableTest::TearDown()
{
    std::cout << " TearDown StartHceInfoParcelableTest." << std::endl;
}

/**
 * @tc.name: Marshalling001
 * @tc.desc: Test Marshalling with empty aids, hits empty list branch.
 * @tc.type: FUNC
 */
HWTEST_F(StartHceInfoParcelableTest, Marshalling001, TestSize.Level1)
{
    StartHceInfoParcelable parcelable;
    MessageParcel parcel;
    ASSERT_TRUE(parcelable.Marshalling(parcel));
}

/**
 * @tc.name: Marshalling002
 * @tc.desc: Test Marshalling with aid count over the max, hits invalid length branch.
 * @tc.type: FUNC
 */
HWTEST_F(StartHceInfoParcelableTest, Marshalling002, TestSize.Level1)
{
    StartHceInfoParcelable parcelable;
    std::vector<std::string> aids(MAX_AID_LIST_NUM_PER_APP + 1, TEST_AID_ONE);
    parcelable.SetAids(aids);
    MessageParcel parcel;
    ASSERT_FALSE(parcelable.Marshalling(parcel));
    ASSERT_TRUE(parcelable.GetAids().size() == MAX_AID_LIST_NUM_PER_APP + 1);
}

/**
 * @tc.name: ParcelConstructor001
 * @tc.desc: Test parcel constructor with valid marshalled data, hits valid aids count branch.
 * @tc.type: FUNC
 */
HWTEST_F(StartHceInfoParcelableTest, ParcelConstructor001, TestSize.Level1)
{
    std::vector<std::string> aids;
    aids.push_back(TEST_AID_ONE);
    AppExecFwk::ElementName element = BuildElement();
    StartHceInfoParcelable origin(aids, element);
    MessageParcel parcel;
    ASSERT_TRUE(origin.Marshalling(parcel));
    parcel.RewindRead(0);
    StartHceInfoParcelable restored(parcel);
    ASSERT_TRUE(restored.GetAids().size() == 1);
    ASSERT_TRUE(restored.GetAids()[0] == TEST_AID_ONE);
    ASSERT_TRUE(restored.GetElement().GetBundleName() == TEST_BUNDLE_NAME);
    ASSERT_TRUE(restored.GetElement().GetAbilityName() == TEST_ABILITY_NAME);
}

/**
 * @tc.name: ParcelConstructor002
 * @tc.desc: Test parcel constructor with aid count over the max, hits invalid length branch.
 * @tc.type: FUNC
 */
HWTEST_F(StartHceInfoParcelableTest, ParcelConstructor002, TestSize.Level1)
{
    MessageParcel parcel;
    parcel.WriteUint32(MAX_AID_LIST_NUM_PER_APP + 1);
    parcel.RewindRead(0);
    StartHceInfoParcelable restored(parcel);
    ASSERT_TRUE(restored.GetAids().size() == 0);
}

/**
 * @tc.name: SetAndGet001
 * @tc.desc: Test SetAids, SetElement, GetAids and GetElement.
 * @tc.type: FUNC
 */
HWTEST_F(StartHceInfoParcelableTest, SetAndGet001, TestSize.Level1)
{
    StartHceInfoParcelable parcelable;
    std::vector<std::string> aids;
    aids.push_back(TEST_AID_ONE);
    aids.push_back(TEST_AID_TWO);
    parcelable.SetAids(aids);
    AppExecFwk::ElementName element = BuildElement();
    parcelable.SetElement(element);
    ASSERT_TRUE(parcelable.GetAids().size() == 2);
    ASSERT_TRUE(parcelable.GetAids()[1] == TEST_AID_TWO);
    ASSERT_TRUE(parcelable.GetElement().GetDeviceID() == TEST_DEVICE_ID);
    ASSERT_TRUE(parcelable.GetElement().GetModuleName() == TEST_MODULE_NAME);
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
