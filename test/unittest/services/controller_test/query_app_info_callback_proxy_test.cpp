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

#include "iquery_app_info_callback.h"
#include "query_app_info_callback_proxy.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;
class QueryAppInfoCallbackProxyTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void QueryAppInfoCallbackProxyTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase QueryAppInfoCallbackProxyTest." << std::endl;
}

void QueryAppInfoCallbackProxyTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase QueryAppInfoCallbackProxyTest." << std::endl;
}

void QueryAppInfoCallbackProxyTest::SetUp()
{
    std::cout << " SetUp QueryAppInfoCallbackProxyTest." << std::endl;
}

void QueryAppInfoCallbackProxyTest::TearDown()
{
    std::cout << " TearDown QueryAppInfoCallbackProxyTest." << std::endl;
}

#ifdef VENDOR_APPLICATIONS_ENABLED
/**
 * @tc.name: OnQueryAppInfo001
 * @tc.desc: Test QueryAppInfoCallbackProxy OnQueryAppInfo query tag app send request error.
 * @tc.type: FUNC
 */
HWTEST_F(QueryAppInfoCallbackProxyTest, OnQueryAppInfo001, TestSize.Level1)
{
    sptr<IRemoteObject> remote =
        sptr<IQueryAppInfoCallback>(new (std::nothrow) IRemoteStub<IQueryAppInfoCallback>());
    QueryAppInfoCallbackProxy queryAppInfoCallbackProxy(remote);
    std::string type = KEY_TAG_APP;
    std::vector<int> techList;
    techList.push_back(static_cast<int>(KITS::TagTechnology::NFC_A_TECH));
    std::vector<AAFwk::Want> hceAppList;
    std::vector<AppExecFwk::ElementName> elementNameList;
    bool ret = queryAppInfoCallbackProxy.OnQueryAppInfo(type, techList, hceAppList, elementNameList);
    ASSERT_TRUE(ret == false);
}

/**
 * @tc.name: OnQueryAppInfo002
 * @tc.desc: Test QueryAppInfoCallbackProxy OnQueryAppInfo query hce app send request error.
 * @tc.type: FUNC
 */
HWTEST_F(QueryAppInfoCallbackProxyTest, OnQueryAppInfo002, TestSize.Level1)
{
    sptr<IRemoteObject> remote =
        sptr<IQueryAppInfoCallback>(new (std::nothrow) IRemoteStub<IQueryAppInfoCallback>());
    QueryAppInfoCallbackProxy queryAppInfoCallbackProxy(remote);
    std::string type = KEY_HCE_APP;
    std::vector<int> techList;
    std::vector<AAFwk::Want> hceAppList;
    std::vector<AppExecFwk::ElementName> elementNameList;
    bool ret = queryAppInfoCallbackProxy.OnQueryAppInfo(type, techList, hceAppList, elementNameList);
    ASSERT_TRUE(ret == false);
}

/**
 * @tc.name: OnQueryAppInfo003
 * @tc.desc: Test QueryAppInfoCallbackProxy OnQueryAppInfo with unknown type.
 * @tc.type: FUNC
 */
HWTEST_F(QueryAppInfoCallbackProxyTest, OnQueryAppInfo003, TestSize.Level1)
{
    sptr<IRemoteObject> remote =
        sptr<IQueryAppInfoCallback>(new (std::nothrow) IRemoteStub<IQueryAppInfoCallback>());
    QueryAppInfoCallbackProxy queryAppInfoCallbackProxy(remote);
    std::string type = "unittest_unknown_type";
    std::vector<int> techList;
    std::vector<AAFwk::Want> hceAppList;
    std::vector<AppExecFwk::ElementName> elementNameList;
    bool ret = queryAppInfoCallbackProxy.OnQueryAppInfo(type, techList, hceAppList, elementNameList);
    ASSERT_TRUE(ret == false);
}

/**
 * @tc.name: OnQueryAppInfo004
 * @tc.desc: Test QueryAppInfoCallbackProxy OnQueryAppInfo with remote nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(QueryAppInfoCallbackProxyTest, OnQueryAppInfo004, TestSize.Level1)
{
    sptr<IRemoteObject> remote = nullptr;
    QueryAppInfoCallbackProxy queryAppInfoCallbackProxy(remote);
    std::string type = KEY_TAG_APP;
    std::vector<int> techList;
    std::vector<AAFwk::Want> hceAppList;
    std::vector<AppExecFwk::ElementName> elementNameList;
    bool ret = queryAppInfoCallbackProxy.OnQueryAppInfo(type, techList, hceAppList, elementNameList);
    ASSERT_TRUE(ret == false);
}
#endif
}
}
}
