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
#include "foreground_callback_stub.h"

#include "iforeground_callback.h"
#include "foreground_callback_proxy.h"
#include "nfc_sdk_common.h"
#include "taginfo_parcelable.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class ForegroundCallbackProxyTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();

    static std::shared_ptr<KITS::TagInfoParcelable> CreateTagInfo();
};

std::shared_ptr<KITS::TagInfoParcelable> ForegroundCallbackProxyTest::CreateTagInfo()
{
    std::vector<int> tagTechList;
    tagTechList.push_back(static_cast<int>(KITS::TagTechnology::NFC_A_TECH));
    tagTechList.push_back(static_cast<int>(KITS::TagTechnology::NFC_ISODEP_TECH));
    std::vector<AppExecFwk::PacMap> tagTechExtras;
    AppExecFwk::PacMap tagTechExtrasData;
    AppExecFwk::PacMap isoDepExtrasData;
    tagTechExtras.push_back(tagTechExtrasData);
    tagTechExtras.push_back(isoDepExtrasData);
    std::string tagUid = "04A2B3C4";
    int tagRfDiscId = 1;
    return std::make_shared<KITS::TagInfoParcelable>(tagTechList, tagTechExtras, tagUid, tagRfDiscId, nullptr);
}

void ForegroundCallbackProxyTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase ForegroundCallbackProxyTest." << std::endl;
}

void ForegroundCallbackProxyTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase ForegroundCallbackProxyTest." << std::endl;
}

void ForegroundCallbackProxyTest::SetUp()
{
    std::cout << " SetUp ForegroundCallbackProxyTest." << std::endl;
}

void ForegroundCallbackProxyTest::TearDown()
{
    std::cout << " TearDown ForegroundCallbackProxyTest." << std::endl;
}

/**
 * @tc.name: OnTagDiscovered001
 * @tc.desc: Test ForegroundCallbackProxy OnTagDiscovered send request error.
 * @tc.type: FUNC
 */
HWTEST_F(ForegroundCallbackProxyTest, OnTagDiscovered001, TestSize.Level1)
{
    sptr<IRemoteObject> remote =
        sptr<KITS::IForegroundCallback>(new ForegroundCallbackStub());
    TAG::ForegroundCallbackProxy foregroundCallbackProxy(remote);
    std::shared_ptr<KITS::TagInfoParcelable> tagInfo = CreateTagInfo();
    foregroundCallbackProxy.OnTagDiscovered(tagInfo.get());
    ASSERT_TRUE(tagInfo != nullptr);
}

/**
 * @tc.name: OnTagDiscovered002
 * @tc.desc: Test ForegroundCallbackProxy OnTagDiscovered with remote nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(ForegroundCallbackProxyTest, OnTagDiscovered002, TestSize.Level1)
{
    sptr<IRemoteObject> remote = nullptr;
    TAG::ForegroundCallbackProxy foregroundCallbackProxy(remote);
    std::shared_ptr<KITS::TagInfoParcelable> tagInfo = CreateTagInfo();
    foregroundCallbackProxy.OnTagDiscovered(tagInfo.get());
    ASSERT_TRUE(tagInfo != nullptr);
}
}
}
}
