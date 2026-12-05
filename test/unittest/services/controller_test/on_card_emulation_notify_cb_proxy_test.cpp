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
#include "on_card_emulation_notify_cb_stub.h"

#include "ion_card_emulation_notify_cb.h"
#include "on_card_emulation_notify_cb_proxy.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class OnCardEmulationNotifyCbProxyTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void OnCardEmulationNotifyCbProxyTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase OnCardEmulationNotifyCbProxyTest." << std::endl;
}

void OnCardEmulationNotifyCbProxyTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase OnCardEmulationNotifyCbProxyTest." << std::endl;
}

void OnCardEmulationNotifyCbProxyTest::SetUp()
{
    std::cout << " SetUp OnCardEmulationNotifyCbProxyTest." << std::endl;
}

void OnCardEmulationNotifyCbProxyTest::TearDown()
{
    std::cout << " TearDown OnCardEmulationNotifyCbProxyTest." << std::endl;
}

#ifdef VENDOR_APPLICATIONS_ENABLED
/**
 * @tc.name: OnCardEmulationNotify001
 * @tc.desc: Test OnCardEmulationNotifyCbProxy OnCardEmulationNotify send request error.
 * @tc.type: FUNC
 */
HWTEST_F(OnCardEmulationNotifyCbProxyTest, OnCardEmulationNotify001, TestSize.Level1)
{
    sptr<IRemoteObject> remote =
        sptr<IOnCardEmulationNotifyCb>(new OnCardEmulationNotifyCbStub());
    OnCardEmulationNotifyCbProxy onCardEmulationNotifyCbProxy(remote);
    uint32_t eventType = 0;
    std::string apduData = "00A40400";
    bool ret = onCardEmulationNotifyCbProxy.OnCardEmulationNotify(eventType, apduData);
    ASSERT_TRUE(ret == false);
}

/**
 * @tc.name: OnCardEmulationNotify002
 * @tc.desc: Test OnCardEmulationNotifyCbProxy OnCardEmulationNotify with remote nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(OnCardEmulationNotifyCbProxyTest, OnCardEmulationNotify002, TestSize.Level1)
{
    sptr<IRemoteObject> remote = nullptr;
    OnCardEmulationNotifyCbProxy onCardEmulationNotifyCbProxy(remote);
    uint32_t eventType = 0;
    std::string apduData = "00A40400";
    bool ret = onCardEmulationNotifyCbProxy.OnCardEmulationNotify(eventType, apduData);
    ASSERT_TRUE(ret == false);
}
#endif
}
}
}
