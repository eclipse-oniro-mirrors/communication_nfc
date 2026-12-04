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

#include "nfc_notification.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
static void TestNtfCallback(int notificationId)
{
    (void)notificationId;
}

class NfcNotificationTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void NfcNotificationTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NfcNotificationTest." << std::endl;
}

void NfcNotificationTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NfcNotificationTest." << std::endl;
}

void NfcNotificationTest::SetUp()
{
    std::cout << " SetUp NfcNotificationTest." << std::endl;
}

void NfcNotificationTest::TearDown()
{
    std::cout << " TearDown NfcNotificationTest." << std::endl;
}

/**
 * @tc.name: GetInstance001
 * @tc.desc: Test NfcNotification GetInstance return same singleton.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationTest, GetInstance001, TestSize.Level1)
{
    TAG::NfcNotification &instance = TAG::NfcNotification::GetInstance();
    TAG::NfcNotification &instance2 = TAG::NfcNotification::GetInstance();
    ASSERT_TRUE(&instance == &instance2);
}

/**
 * @tc.name: GetPixelMap001
 * @tc.desc: Test NfcNotification GetPixelMap with nonexistent icon path.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationTest, GetPixelMap001, TestSize.Level1)
{
    TAG::NfcNotification &instance = TAG::NfcNotification::GetInstance();
    instance.GetPixelMap("nfc_unittest_nonexist_icon.png");
    ASSERT_TRUE(instance.nfcIconPixelMap_ == nullptr);
}

/**
 * @tc.name: RegNotificationCallback001
 * @tc.desc: Test NfcNotification RegNotificationCallback set callback.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationTest, RegNotificationCallback001, TestSize.Level1)
{
    TAG::NfcNotification &instance = TAG::NfcNotification::GetInstance();
    instance.RegNotificationCallback(TestNtfCallback);
    instance.RegNotificationCallback(nullptr);
    ASSERT_TRUE(&TAG::NfcNotification::GetInstance() == &instance);
}

/**
 * @tc.name: PublishNfcNotification001
 * @tc.desc: Test NfcNotification PublishNfcNotification with id below lower bound.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationTest, PublishNfcNotification001, TestSize.Level1)
{
    TAG::NfcNotification &instance = TAG::NfcNotification::GetInstance();
    instance.PublishNfcNotification(true, 113999, "testCard", 0);
    ASSERT_TRUE(&TAG::NfcNotification::GetInstance() == &instance);
}

/**
 * @tc.name: PublishNfcNotification002
 * @tc.desc: Test NfcNotification PublishNfcNotification with id above upper bound.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationTest, PublishNfcNotification002, TestSize.Level1)
{
    TAG::NfcNotification &instance = TAG::NfcNotification::GetInstance();
    instance.PublishNfcNotification(true, 114008, "testCard", 0);
    ASSERT_TRUE(&TAG::NfcNotification::GetInstance() == &instance);
}

/**
 * @tc.name: PublishNfcNotification003
 * @tc.desc: Test NfcNotification PublishNfcNotification with default tag id.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationTest, PublishNfcNotification003, TestSize.Level1)
{
    TAG::NfcNotification &instance = TAG::NfcNotification::GetInstance();
    instance.PublishNfcNotification(false, 114000, "testCard", 100);
    ASSERT_TRUE(&TAG::NfcNotification::GetInstance() == &instance);
}
}
}
}
