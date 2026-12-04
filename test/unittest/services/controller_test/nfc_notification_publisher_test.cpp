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

#include "nfc_notification_publisher.h"
#include "nfc_service.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class NfcNotificationPublisherTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void NfcNotificationPublisherTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NfcNotificationPublisherTest." << std::endl;
}

void NfcNotificationPublisherTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NfcNotificationPublisherTest." << std::endl;
}

void NfcNotificationPublisherTest::SetUp()
{
    std::cout << " SetUp NfcNotificationPublisherTest." << std::endl;
}

void NfcNotificationPublisherTest::TearDown()
{
    std::cout << " TearDown NfcNotificationPublisherTest." << std::endl;
}

/**
 * @tc.name: GetInstance001
 * @tc.desc: Test NfcNotificationPublisher GetInstance return same singleton.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationPublisherTest, GetInstance001, TestSize.Level1)
{
    TAG::NfcNotificationPublisher &instance = TAG::NfcNotificationPublisher::GetInstance();
    TAG::NfcNotificationPublisher &instance2 = TAG::NfcNotificationPublisher::GetInstance();
    ASSERT_TRUE(&instance == &instance2);
}

/**
 * @tc.name: PublishNfcNotification001
 * @tc.desc: Test NfcNotificationPublisher PublishNfcNotification with default tag id.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationPublisherTest, PublishNfcNotification001, TestSize.Level1)
{
    TAG::NfcNotificationPublisher &instance = TAG::NfcNotificationPublisher::GetInstance();
    instance.PublishNfcNotification(TAG::NFC_TAG_DEFAULT_NOTIFICATION_ID, "testCard", 0);
    ASSERT_TRUE(&TAG::NfcNotificationPublisher::GetInstance() == &instance);
}

/**
 * @tc.name: PublishNfcNotification002
 * @tc.desc: Test NfcNotificationPublisher PublishNfcNotification with no hap supported id.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationPublisherTest, PublishNfcNotification002, TestSize.Level1)
{
    TAG::NfcNotificationPublisher &instance = TAG::NfcNotificationPublisher::GetInstance();
    instance.PublishNfcNotification(TAG::NFC_NO_HAP_SUPPORTED_NOTIFICATION_ID, "testCard", 0);
    ASSERT_TRUE(&TAG::NfcNotificationPublisher::GetInstance() == &instance);
}

/**
 * @tc.name: RegNotificationCallback001
 * @tc.desc: Test NfcNotificationPublisher RegNotificationCallback first register.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationPublisherTest, RegNotificationCallback001, TestSize.Level1)
{
    TAG::NfcNotificationPublisher &instance = TAG::NfcNotificationPublisher::GetInstance();
    std::weak_ptr<NfcService> nfcService;
    instance.RegNotificationCallback(nfcService);
    ASSERT_TRUE(instance.isInitialized_ == true);
}

/**
 * @tc.name: RegNotificationCallback002
 * @tc.desc: Test NfcNotificationPublisher RegNotificationCallback second register keeps init state.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationPublisherTest, RegNotificationCallback002, TestSize.Level1)
{
    TAG::NfcNotificationPublisher &instance = TAG::NfcNotificationPublisher::GetInstance();
    std::shared_ptr<NfcService> nfcService = std::make_shared<NfcService>();
    instance.RegNotificationCallback(nfcService);
    ASSERT_TRUE(instance.isInitialized_ == true);
    ASSERT_TRUE(instance.nfcService_.expired() == false);
}

/**
 * @tc.name: IsNfcNtfDisabled001
 * @tc.desc: Test NfcNotificationPublisher IsNfcNtfDisabled default off.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationPublisherTest, IsNfcNtfDisabled001, TestSize.Level1)
{
    bool disabled = TAG::NfcNotificationPublisher::GetInstance().IsNfcNtfDisabled();
    ASSERT_TRUE(disabled == false);
}

/**
 * @tc.name: OnNotificationButtonClicked001
 * @tc.desc: Test NfcNotificationPublisher OnNotificationButtonClicked with nfcService_ nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationPublisherTest, OnNotificationButtonClicked001, TestSize.Level1)
{
    TAG::NfcNotificationPublisher &instance = TAG::NfcNotificationPublisher::GetInstance();
    instance.nfcService_.reset();
    instance.OnNotificationButtonClicked(TAG::NFC_TAG_DEFAULT_NOTIFICATION_ID);
    ASSERT_TRUE(instance.nfcService_.expired() == true);
}
}
}
}
