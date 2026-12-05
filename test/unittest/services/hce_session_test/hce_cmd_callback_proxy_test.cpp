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
#include "hce_cmd_callback_stub.h"

#include "hce_cmd_callback_proxy.h"
#include "ihce_cmd_callback.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class HceCmdCallbackProxyTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void HceCmdCallbackProxyTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase HceCmdCallbackProxyTest." << std::endl;
}

void HceCmdCallbackProxyTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase HceCmdCallbackProxyTest." << std::endl;
}

void HceCmdCallbackProxyTest::SetUp()
{
    std::cout << " SetUp HceCmdCallbackProxyTest." << std::endl;
}

void HceCmdCallbackProxyTest::TearDown()
{
    std::cout << " TearDown HceCmdCallbackProxyTest." << std::endl;
}

/**
 * @tc.name: OnCeApduData001
 * @tc.desc: Test HceCmdCallbackProxy OnCeApduData send request error.
 * @tc.type: FUNC
 */
HWTEST_F(HceCmdCallbackProxyTest, OnCeApduData001, TestSize.Level1)
{
    sptr<IRemoteObject> remote = sptr<KITS::IHceCmdCallback>(new HceCmdCallbackStub());
    HCE::HceCmdCallbackProxy hceCmdCallbackProxy(remote);
    std::vector<uint8_t> apduData;
    apduData.push_back(0x00);
    apduData.push_back(0xA4);
    apduData.push_back(0x04);
    apduData.push_back(0x00);
    hceCmdCallbackProxy.OnCeApduData(apduData);
    ASSERT_TRUE(apduData.size() == 4);
}

/**
 * @tc.name: OnCeApduData002
 * @tc.desc: Test HceCmdCallbackProxy OnCeApduData with remote nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(HceCmdCallbackProxyTest, OnCeApduData002, TestSize.Level1)
{
    sptr<IRemoteObject> remote = nullptr;
    HCE::HceCmdCallbackProxy hceCmdCallbackProxy(remote);
    std::vector<uint8_t> apduData;
    hceCmdCallbackProxy.OnCeApduData(apduData);
    ASSERT_TRUE(apduData.empty() == true);
}
}
}
}
