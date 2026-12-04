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

#include "nfc_event_publisher.h"
#include "nfc_sdk_common.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class NfcEventPublisherTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void NfcEventPublisherTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NfcEventPublisherTest." << std::endl;
}

void NfcEventPublisherTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NfcEventPublisherTest." << std::endl;
}

void NfcEventPublisherTest::SetUp()
{
    std::cout << " SetUp NfcEventPublisherTest." << std::endl;
}

void NfcEventPublisherTest::TearDown()
{
    std::cout << " TearDown NfcEventPublisherTest." << std::endl;
}

/**
 * @tc.name: PublishNfcStateChanged001
 * @tc.desc: Test NfcEventPublisher PublishNfcStateChanged with state on.
 * @tc.type: FUNC
 */
HWTEST_F(NfcEventPublisherTest, PublishNfcStateChanged001, TestSize.Level1)
{
    NfcEventPublisher::PublishNfcStateChanged(KITS::STATE_ON);
    ASSERT_TRUE(std::string(KITS::NFC_EXTRA_STATE) == "ohos.nfc.extra.ADAPTER_STATE");
}

/**
 * @tc.name: PublishNfcStateChanged002
 * @tc.desc: Test NfcEventPublisher PublishNfcStateChanged with state off.
 * @tc.type: FUNC
 */
HWTEST_F(NfcEventPublisherTest, PublishNfcStateChanged002, TestSize.Level1)
{
    NfcEventPublisher::PublishNfcStateChanged(KITS::STATE_OFF);
    ASSERT_TRUE(std::string(KITS::COMMON_EVENT_NFC_ACTION_STATE_CHANGED) ==
        "usual.event.nfc.action.ADAPTER_STATE_CHANGED");
}

/**
 * @tc.name: PublishNfcFieldStateChanged001
 * @tc.desc: Test NfcEventPublisher PublishNfcFieldStateChanged with field on.
 * @tc.type: FUNC
 */
HWTEST_F(NfcEventPublisherTest, PublishNfcFieldStateChanged001, TestSize.Level1)
{
    NfcEventPublisher::PublishNfcFieldStateChanged(true);
    ASSERT_TRUE(std::string(KITS::COMMON_EVENT_NFC_ACTION_RF_FIELD_ON_DETECTED) ==
        "usual.event.nfc.action.RF_FIELD_ON_DETECTED");
}

/**
 * @tc.name: PublishNfcFieldStateChanged002
 * @tc.desc: Test NfcEventPublisher PublishNfcFieldStateChanged with field off.
 * @tc.type: FUNC
 */
HWTEST_F(NfcEventPublisherTest, PublishNfcFieldStateChanged002, TestSize.Level1)
{
    NfcEventPublisher::PublishNfcFieldStateChanged(false);
    ASSERT_TRUE(std::string(KITS::COMMON_EVENT_NFC_ACTION_RF_FIELD_OFF_DETECTED) ==
        "usual.event.nfc.action.RF_FIELD_OFF_DETECTED");
}
}
}
}
