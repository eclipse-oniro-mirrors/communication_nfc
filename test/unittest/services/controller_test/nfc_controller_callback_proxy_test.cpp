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
#include "nfc_controller_callback_stub.h"

#include "infc_controller_callback.h"
#include "nfc_controller_callback_proxy.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class NfcControllerCallbackProxyTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void NfcControllerCallbackProxyTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NfcControllerCallbackProxyTest." << std::endl;
}

void NfcControllerCallbackProxyTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NfcControllerCallbackProxyTest." << std::endl;
}

void NfcControllerCallbackProxyTest::SetUp()
{
    std::cout << " SetUp NfcControllerCallbackProxyTest." << std::endl;
}

void NfcControllerCallbackProxyTest::TearDown()
{
    std::cout << " TearDown NfcControllerCallbackProxyTest." << std::endl;
}

/**
 * @tc.name: OnNfcStateChanged001
 * @tc.desc: Test NfcControllerCallBackProxy OnNfcStateChanged send request error.
 * @tc.type: FUNC
 */
HWTEST_F(NfcControllerCallbackProxyTest, OnNfcStateChanged001, TestSize.Level1)
{
    sptr<IRemoteObject> remote = sptr<INfcControllerCallback>(new NfcControllerCallBackStub());
    NfcControllerCallBackProxy nfcControllerCallBackProxy(remote);
    nfcControllerCallBackProxy.OnNfcStateChanged(KITS::STATE_ON);
    ASSERT_TRUE(nfcControllerCallBackProxy.Remote() == remote);
}

/**
 * @tc.name: OnNfcStateChanged002
 * @tc.desc: Test NfcControllerCallBackProxy OnNfcStateChanged with remote nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(NfcControllerCallbackProxyTest, OnNfcStateChanged002, TestSize.Level1)
{
    sptr<IRemoteObject> remote = nullptr;
    NfcControllerCallBackProxy nfcControllerCallBackProxy(remote);
    nfcControllerCallBackProxy.OnNfcStateChanged(KITS::STATE_OFF);
    ASSERT_TRUE(nfcControllerCallBackProxy.Remote() == nullptr);
}
}
}
}
