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

#include "message_parcel.h"
#include "nfc_sdk_common.h"
#include "start_hce_info_parcelable.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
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
 * @tc.name: StartHceInfoParcelableConstructor001
 * @tc.desc: Test StartHceInfoParcelable constructor with aids and element.
 * @tc.type: FUNC
 */
HWTEST_F(StartHceInfoParcelableTest, StartHceInfoParcelableConstructor001, TestSize.Level1)
{
    std::vector<std::string> aids;
    aids.push_back("A000000004");
    AppExecFwk::ElementName element;
    element.SetBundleName("com.example.test");
    element.SetAbilityName("TestAbility");
    KITS::StartHceInfoParcelable startHceInfo(aids, element);
    ASSERT_TRUE(startHceInfo.GetAids().size() == 1);
    ASSERT_TRUE(startHceInfo.GetElement().GetBundleName() == "com.example.test");
}

/**
 * @tc.name: Marshalling001
 * @tc.desc: Test StartHceInfoParcelable Marshalling with one aid.
 * @tc.type: FUNC
 */
HWTEST_F(StartHceInfoParcelableTest, Marshalling001, TestSize.Level1)
{
    KITS::StartHceInfoParcelable startHceInfo;
    std::vector<std::string> aids;
    aids.push_back("A000000004");
    startHceInfo.SetAids(aids);
    AppExecFwk::ElementName element;
    element.SetBundleName("com.example.test");
    startHceInfo.SetElement(element);
    MessageParcel parcel;
    bool ret = startHceInfo.Marshalling(parcel);
    ASSERT_TRUE(ret == true);
    ASSERT_TRUE(parcel.ReadUint32() == 1);
    ASSERT_TRUE(parcel.ReadString() == "A000000004");
}

/**
 * @tc.name: Marshalling002
 * @tc.desc: Test StartHceInfoParcelable Marshalling with over max aid list.
 * @tc.type: FUNC
 */
HWTEST_F(StartHceInfoParcelableTest, Marshalling002, TestSize.Level1)
{
    KITS::StartHceInfoParcelable startHceInfo;
    std::vector<std::string> aids;
    for (uint32_t i = 0; i <= KITS::MAX_AID_LIST_NUM_PER_APP; i++) {
        aids.push_back("A000000004");
    }
    startHceInfo.SetAids(aids);
    MessageParcel parcel;
    bool ret = startHceInfo.Marshalling(parcel);
    ASSERT_TRUE(ret == false);
}

/**
 * @tc.name: StartHceInfoParcelableParcelConstructor001
 * @tc.desc: Test StartHceInfoParcelable parcel constructor roundtrip.
 * @tc.type: FUNC
 */
HWTEST_F(StartHceInfoParcelableTest, StartHceInfoParcelableParcelConstructor001, TestSize.Level1)
{
    KITS::StartHceInfoParcelable startHceInfo;
    std::vector<std::string> aids;
    aids.push_back("A000000004");
    aids.push_back("D276000085");
    startHceInfo.SetAids(aids);
    AppExecFwk::ElementName element;
    element.SetBundleName("com.example.test");
    startHceInfo.SetElement(element);
    MessageParcel parcel;
    startHceInfo.Marshalling(parcel);
    KITS::StartHceInfoParcelable startHceInfoFromParcel(parcel);
    ASSERT_TRUE(startHceInfoFromParcel.GetAids().size() == 2);
    ASSERT_TRUE(startHceInfoFromParcel.GetAids()[0] == "A000000004");
    ASSERT_TRUE(startHceInfoFromParcel.GetElement().GetBundleName() == "com.example.test");
}

/**
 * @tc.name: StartHceInfoParcelableParcelConstructor002
 * @tc.desc: Test StartHceInfoParcelable parcel constructor with invalid length.
 * @tc.type: FUNC
 */
HWTEST_F(StartHceInfoParcelableTest, StartHceInfoParcelableParcelConstructor002, TestSize.Level1)
{
    MessageParcel parcel;
    parcel.WriteUint32(KITS::MAX_AID_LIST_NUM_PER_APP + 1);
    KITS::StartHceInfoParcelable startHceInfo(parcel);
    ASSERT_TRUE(startHceInfo.GetAids().empty() == true);
}
}
}
}
