/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "setting_data_share_impl.h"
#include "nfc_sdk_common.h"
#include "nfc_service_ipc_interface_code.h"
#include "nfc_service.h"

namespace OHOS {
namespace NFC {
namespace TEST {
    using namespace testing::ext;
    using namespace OHOS::NFC;
    using namespace OHOS::NFC::KITS;

    class SettingDataShareImplTest : public testing::Test {
    public:
        static void SetUpTestCase();
        static void TearDownTestCase();
        void SetUp();
        void TearDown();
    };

void SettingDataShareImplTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase SettingDataShareImplTest." << std::endl;
}

void SettingDataShareImplTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase SettingDataShareImplTest." << std::endl;
}

void SettingDataShareImplTest::SetUp()
{
    std::cout << " SetUp SettingDataShareImplTest." << std::endl;
}

void SettingDataShareImplTest::TearDown()
{
    std::cout << " TearDown SettingDataShareImplTest." << std::endl;
}

/**
 * @tc.name: ReleaseDataObserver001
 * @tc.desc: Test SettingDataShareImplTest ReleaseDataObserver.
 * @tc.type: FUNC
 */
HWTEST_F(SettingDataShareImplTest, ReleaseDataObserver001, TestSize.Level1)
{
    std::shared_ptr<SettingDataShareImpl> settingDataShareImpl = std::make_shared<SettingDataShareImpl>();
    sptr<AAFwk::IDataAbilityObserver> dataObserver;
    settingDataShareImpl->dataShareHelper_ = nullptr;
    Uri uri(KITS::NFC_DATA_URI);
    ErrorCode errorCode = settingDataShareImpl->ReleaseDataObserver(uri, dataObserver);
    ASSERT_TRUE(errorCode == ERR_NONE);
}

/**
 * @tc.name: SetElementName001
 * @tc.desc: Test SettingDataShareImplTest SetElementName.
 * @tc.type: FUNC
 */
HWTEST_F(SettingDataShareImplTest, SetElementName001, TestSize.Level1)
{
    std::shared_ptr<SettingDataShareImpl> settingDataShareImpl = std::make_shared<SettingDataShareImpl>();
    Uri uri(KITS::NFC_DATA_URI);
    std::string column = "test";
    ElementName value;
    value.GetURI() = "";
    settingDataShareImpl->SetElementName(uri, column, value);
    settingDataShareImpl->dataShareHelper_ = nullptr;
    ErrorCode errorCode = settingDataShareImpl->SetElementName(uri, column, value);
    ASSERT_TRUE(errorCode == ERR_NONE);
}

/**
 * @tc.name: GetElementName001
 * @tc.desc: Test SettingDataShareImplTest GetElementName.
 * @tc.type: FUNC
 */
HWTEST_F(SettingDataShareImplTest, GetElementName001, TestSize.Level1)
{
    std::shared_ptr<SettingDataShareImpl> settingDataShareImpl = std::make_shared<SettingDataShareImpl>();
    Uri uri(KITS::NFC_DATA_URI);
    std::string column = "test";
    ElementName value;
    settingDataShareImpl->GetElementName(uri, column, value);
    settingDataShareImpl->dataShareHelper_ = nullptr;
    ErrorCode errorCode = settingDataShareImpl->GetElementName(uri, column, value);
    ASSERT_TRUE(errorCode == ERR_NFC_DATABASE_RW);
}

/**
 * @tc.name: ParseElementURI001
 * @tc.desc: Test ParseElementURI with empty uri returns false.
 * @tc.type: FUNC
 */
HWTEST_F(SettingDataShareImplTest, ParseElementURI001, TestSize.Level1)
{
    std::shared_ptr<SettingDataShareImpl> settingDataShareImpl = std::make_shared<SettingDataShareImpl>();
    ElementName value;
    bool ret = settingDataShareImpl->ParseElementURI("", value);
    ASSERT_TRUE(!ret);
}

/**
 * @tc.name: ParseElementURI002
 * @tc.desc: Test ParseElementURI with too many separators returns false.
 * @tc.type: FUNC
 */
HWTEST_F(SettingDataShareImplTest, ParseElementURI002, TestSize.Level1)
{
    std::shared_ptr<SettingDataShareImpl> settingDataShareImpl = std::make_shared<SettingDataShareImpl>();
    ElementName value;
    bool ret = settingDataShareImpl->ParseElementURI("a/b/c", value);
    ASSERT_TRUE(!ret);
}

/**
 * @tc.name: ParseElementURI003
 * @tc.desc: Test ParseElementURI parses bundle and ability name.
 * @tc.type: FUNC
 */
HWTEST_F(SettingDataShareImplTest, ParseElementURI003, TestSize.Level1)
{
    std::shared_ptr<SettingDataShareImpl> settingDataShareImpl = std::make_shared<SettingDataShareImpl>();
    ElementName value;
    bool ret = settingDataShareImpl->ParseElementURI("bundle/ability", value);
    ASSERT_TRUE(ret);
    ASSERT_TRUE(value.GetBundleName() == "bundle");
    ASSERT_TRUE(value.GetAbilityName() == "ability");
}

/**
 * @tc.name: Split001
 * @tc.desc: Test Split splits string with delimiter.
 * @tc.type: FUNC
 */
HWTEST_F(SettingDataShareImplTest, Split001, TestSize.Level1)
{
    std::shared_ptr<SettingDataShareImpl> settingDataShareImpl = std::make_shared<SettingDataShareImpl>();
    std::vector<std::string> vec;
    settingDataShareImpl->Split("a/b", "/", vec);
    ASSERT_TRUE(vec.size() == 2);
    ASSERT_TRUE(vec[0] == "a");
    ASSERT_TRUE(vec[1] == "b");
}

/**
 * @tc.name: Split002
 * @tc.desc: Test Split with trailing delimiter skips empty tail.
 * @tc.type: FUNC
 */
HWTEST_F(SettingDataShareImplTest, Split002, TestSize.Level1)
{
    std::shared_ptr<SettingDataShareImpl> settingDataShareImpl = std::make_shared<SettingDataShareImpl>();
    std::vector<std::string> vec;
    settingDataShareImpl->Split("a/b/", "/", vec);
    ASSERT_TRUE(vec.size() == 2);
    ASSERT_TRUE(vec[1] == "b");
}

/**
 * @tc.name: Split003
 * @tc.desc: Test Split without delimiter returns whole string.
 * @tc.type: FUNC
 */
HWTEST_F(SettingDataShareImplTest, Split003, TestSize.Level1)
{
    std::shared_ptr<SettingDataShareImpl> settingDataShareImpl = std::make_shared<SettingDataShareImpl>();
    std::vector<std::string> vec;
    settingDataShareImpl->Split("ab", "/", vec);
    ASSERT_TRUE(vec.size() == 1);
    ASSERT_TRUE(vec[0] == "ab");
}

/**
 * @tc.name: CreateDataShareHelper001
 * @tc.desc: Test CreateDataShareHelper with null remote object returns null helper.
 * @tc.type: FUNC
 */
HWTEST_F(SettingDataShareImplTest, CreateDataShareHelper001, TestSize.Level1)
{
    std::shared_ptr<SettingDataShareImpl> settingDataShareImpl = std::make_shared<SettingDataShareImpl>();
    settingDataShareImpl->remoteObj_ = nullptr;
    std::shared_ptr<DataShare::DataShareHelper> helper = settingDataShareImpl->CreateDataShareHelper();
    ASSERT_TRUE(helper == nullptr);
}

/**
 * @tc.name: RegisterDataObserver001
 * @tc.desc: Test RegisterDataObserver with null observer returns database error.
 * @tc.type: FUNC
 */
HWTEST_F(SettingDataShareImplTest, RegisterDataObserver001, TestSize.Level1)
{
    std::shared_ptr<SettingDataShareImpl> settingDataShareImpl = std::make_shared<SettingDataShareImpl>();
    Uri uri(KITS::NFC_DATA_URI);
    sptr<AAFwk::IDataAbilityObserver> dataObserver = nullptr;
    ErrorCode errorCode = settingDataShareImpl->RegisterDataObserver(uri, dataObserver);
    ASSERT_TRUE(errorCode == ERR_NFC_DATABASE_RW);
}
}
}
}