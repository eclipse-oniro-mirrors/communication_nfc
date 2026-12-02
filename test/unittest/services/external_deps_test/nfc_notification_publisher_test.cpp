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
#include <string>

#include "nfc_data_share_impl.h"
#include "nfc_notification_publisher.h"
#include "nfc_sdk_common.h"
#include "uri.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;

namespace {
const char *NFC_NOT_DISTURB_KEY = "settings.nfc.not_disturb";
const char *NFC_NOT_DISTURB_URI =
    "datashare:///com.ohos.settingsdata/entry/settingsdata/SETTINGSDATA?Proxy=true&key=settings.nfc.not_disturb";
} // namespace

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
 * @tc.name: IsNfcNtfDisabledOn001
 * @tc.desc: Test NfcNotificationPublisher IsNfcNtfDisabled returns true when switch is on.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationPublisherTest, IsNfcNtfDisabledOn001, TestSize.Level1)
{
    Uri uri(NFC_NOT_DISTURB_URI);
    auto dataShare = NfcDataShareImpl::GetInstance();
    ASSERT_TRUE(dataShare != nullptr);
    int on = 1;
    ASSERT_TRUE(dataShare->SetValue(uri, NFC_NOT_DISTURB_KEY, on) == KITS::ERR_NONE);
    ASSERT_TRUE(NfcNotificationPublisher::GetInstance().IsNfcNtfDisabled());
}

/**
 * @tc.name: IsNfcNtfDisabledOff001
 * @tc.desc: Test NfcNotificationPublisher IsNfcNtfDisabled returns false when switch is off.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationPublisherTest, IsNfcNtfDisabledOff001, TestSize.Level1)
{
    Uri uri(NFC_NOT_DISTURB_URI);
    auto dataShare = NfcDataShareImpl::GetInstance();
    ASSERT_TRUE(dataShare != nullptr);
    int off = 0;
    ASSERT_TRUE(dataShare->SetValue(uri, NFC_NOT_DISTURB_KEY, off) == KITS::ERR_NONE);
    ASSERT_FALSE(NfcNotificationPublisher::GetInstance().IsNfcNtfDisabled());
}

/**
 * @tc.name: PublishNfcNotification001
 * @tc.desc: Test NfcNotificationPublisher PublishNfcNotification without loaded library.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationPublisherTest, PublishNfcNotification001, TestSize.Level1)
{
    NfcNotificationPublisher::GetInstance().PublishNfcNotification(
        NFC_NO_HAP_SUPPORTED_NOTIFICATION_ID, "dt.bundle", 0);
    ASSERT_TRUE(NfcDataShareImpl::GetInstance() != nullptr);
}

/**
 * @tc.name: OnNotificationButtonClicked001
 * @tc.desc: Test NfcNotificationPublisher OnNotificationButtonClicked with valid service.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationPublisherTest, OnNotificationButtonClicked001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    NfcNotificationPublisher::GetInstance().RegNotificationCallback(service);
    NfcNotificationPublisher::GetInstance().OnNotificationButtonClicked(NFC_TAG_DEFAULT_NOTIFICATION_ID);
    ASSERT_TRUE(service != nullptr);
}

/**
 * @tc.name: OnNotificationButtonClickedExpired001
 * @tc.desc: Test NfcNotificationPublisher OnNotificationButtonClicked with expired service.
 * @tc.type: FUNC
 */
HWTEST_F(NfcNotificationPublisherTest, OnNotificationButtonClickedExpired001, TestSize.Level1)
{
    NfcNotificationPublisher::GetInstance().OnNotificationButtonClicked(NFC_TAG_DEFAULT_NOTIFICATION_ID);
    ASSERT_TRUE(NfcDataShareImpl::GetInstance() != nullptr);
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
