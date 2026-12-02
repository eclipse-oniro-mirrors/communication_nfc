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

#include <gtest/gtest.h>
#include <string>

#include "notification/nfc_notification.h"

namespace OHOS {
namespace NFC {
namespace TAG {
namespace TEST {
using namespace testing::ext;

namespace {
const int INVALID_NOTIFICATION_ID_HIGH = 200000;
const int INVALID_NOTIFICATION_ID_LOW = 0;
const int TAG_DEFAULT_NOTIFICATION_ID = 114000;
const int BT_NOTIFICATION_ID = 114001;
const int WIFI_NOTIFICATION_ID = 114002;
const int TRANSPORT_CARD_NOTIFICATION_ID = 114003;
const int BROWSER_NOTIFICATION_ID = 114004;
const int HCE_AID_CONFLICTED_NOTIFICATION_ID = 114005;
const int NO_HAP_SUPPORTED_NOTIFICATION_ID = 114006;
const int TEXT_NOTIFICATION_ID = 114007;
const int TRANSPORT_CARD_BALANCE = 1000;
const char *TRANSPORT_CARD_NAME = "TestCard";
const char *BROWSER_LINK = "https://test.nfc";

void TestNtfCallback(int notificationId)
{
    (void)notificationId;
}
} // namespace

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
 * @tc.name: PublishNfcNotification001
 * @tc.desc: Test PublishNfcNotification with id >= NFC_NTF_END, hits invalid id early return.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationTest, PublishNfcNotification001, TestSize.Level1)
{
    NfcNotification &notification = NfcNotification::GetInstance();
    notification.PublishNfcNotification(false, INVALID_NOTIFICATION_ID_HIGH, "", 0);
    ASSERT_TRUE(notification.nfcIconPixelMap_ == nullptr);
}

/**
 * @tc.name: PublishNfcNotification002
 * @tc.desc: Test PublishNfcNotification with id < NFC_TAG_DEFAULT_NTF_ID, hits invalid id early return.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationTest, PublishNfcNotification002, TestSize.Level1)
{
    NfcNotification &notification = NfcNotification::GetInstance();
    notification.PublishNfcNotification(false, INVALID_NOTIFICATION_ID_LOW, "", 0);
    ASSERT_TRUE(notification.nfcIconPixelMap_ == nullptr);
}

/**
 * @tc.name: PublishNfcNotification003
 * @tc.desc: Test PublishNfcNotification with default tag id, hits default title/text branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationTest, PublishNfcNotification003, TestSize.Level1)
{
    NfcNotification &notification = NfcNotification::GetInstance();
    notification.PublishNfcNotification(false, TAG_DEFAULT_NOTIFICATION_ID, "", 0);
    ASSERT_TRUE(notification.nfcIconPixelMap_ == nullptr);
}

/**
 * @tc.name: PublishNfcNotification004
 * @tc.desc: Test PublishNfcNotification with default tag id in not disturb mode, hits non whitelist branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationTest, PublishNfcNotification004, TestSize.Level1)
{
    NfcNotification &notification = NfcNotification::GetInstance();
    notification.PublishNfcNotification(true, TAG_DEFAULT_NOTIFICATION_ID, "", 0);
    ASSERT_TRUE(notification.nfcIconPixelMap_ == nullptr);
}

/**
 * @tc.name: PublishNfcNotification005
 * @tc.desc: Test PublishNfcNotification with bluetooth id, hits bluetooth content branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationTest, PublishNfcNotification005, TestSize.Level1)
{
    NfcNotification &notification = NfcNotification::GetInstance();
    notification.PublishNfcNotification(false, BT_NOTIFICATION_ID, "NfcBtDevice", 0);
    ASSERT_TRUE(notification.nfcIconPixelMap_ == nullptr);
}

/**
 * @tc.name: PublishNfcNotification006
 * @tc.desc: Test PublishNfcNotification with wifi id, hits wifi content branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationTest, PublishNfcNotification006, TestSize.Level1)
{
    NfcNotification &notification = NfcNotification::GetInstance();
    notification.PublishNfcNotification(false, WIFI_NOTIFICATION_ID, "NfcWifiDevice", 0);
    ASSERT_TRUE(notification.nfcIconPixelMap_ == nullptr);
}

/**
 * @tc.name: PublishNfcNotification007
 * @tc.desc: Test PublishNfcNotification with transport card id, hits transport card content branch and whitelist.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationTest, PublishNfcNotification007, TestSize.Level1)
{
    NfcNotification &notification = NfcNotification::GetInstance();
    notification.PublishNfcNotification(true, TRANSPORT_CARD_NOTIFICATION_ID, TRANSPORT_CARD_NAME,
        TRANSPORT_CARD_BALANCE);
    ASSERT_TRUE(notification.nfcIconPixelMap_ == nullptr);
}

/**
 * @tc.name: PublishNfcNotification008
 * @tc.desc: Test PublishNfcNotification with browser id, hits open link content branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationTest, PublishNfcNotification008, TestSize.Level1)
{
    NfcNotification &notification = NfcNotification::GetInstance();
    notification.PublishNfcNotification(false, BROWSER_NOTIFICATION_ID, BROWSER_LINK, 0);
    ASSERT_TRUE(notification.nfcIconPixelMap_ == nullptr);
}

/**
 * @tc.name: PublishNfcNotification009
 * @tc.desc: Test PublishNfcNotification with hce aid conflicted id, hits conflict content branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationTest, PublishNfcNotification009, TestSize.Level1)
{
    NfcNotification &notification = NfcNotification::GetInstance();
    notification.PublishNfcNotification(false, HCE_AID_CONFLICTED_NOTIFICATION_ID, "", 0);
    ASSERT_TRUE(notification.nfcIconPixelMap_ == nullptr);
}

/**
 * @tc.name: PublishNfcNotification010
 * @tc.desc: Test PublishNfcNotification with no hap supported id, hits no hap content branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationTest, PublishNfcNotification010, TestSize.Level1)
{
    NfcNotification &notification = NfcNotification::GetInstance();
    notification.PublishNfcNotification(false, NO_HAP_SUPPORTED_NOTIFICATION_ID, "", 0);
    ASSERT_TRUE(notification.nfcIconPixelMap_ == nullptr);
}

/**
 * @tc.name: PublishNfcNotification011
 * @tc.desc: Test PublishNfcNotification with text id, hits text content branch.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationTest, PublishNfcNotification011, TestSize.Level1)
{
    NfcNotification &notification = NfcNotification::GetInstance();
    notification.PublishNfcNotification(false, TEXT_NOTIFICATION_ID, "", 0);
    ASSERT_TRUE(notification.nfcIconPixelMap_ == nullptr);
}

/**
 * @tc.name: RegNotificationCallback001
 * @tc.desc: Test RegNotificationCallback registers a callback without changing icon state.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationTest, RegNotificationCallback001, TestSize.Level1)
{
    NfcNotification &notification = NfcNotification::GetInstance();
    notification.RegNotificationCallback(TestNtfCallback);
    notification.RegNotificationCallback(nullptr);
    ASSERT_TRUE(notification.nfcIconPixelMap_ == nullptr);
}
} // namespace TEST
} // namespace TAG
} // namespace NFC
} // namespace OHOS
