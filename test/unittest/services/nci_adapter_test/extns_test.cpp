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
#include <cstdint>

#include "extns.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC::NCI;

class ExtnsTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void ExtnsTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase ExtnsTest." << std::endl;
}

void ExtnsTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase ExtnsTest." << std::endl;
}

void ExtnsTest::SetUp()
{
    std::cout << " SetUp ExtnsTest." << std::endl;
}

void ExtnsTest::TearDown()
{
    std::cout << " TearDown ExtnsTest." << std::endl;
}

/**
 * @tc.name: GetInstance001
 * @tc.desc: Test Extns singleton always returns the same instance.
 * @tc.type: FUNC
 */
HWTEST_F(ExtnsTest, GetInstance001, TestSize.Level1)
{
    Extns &first = Extns::GetInstance();
    Extns &second = Extns::GetInstance();
    ASSERT_TRUE(&first == &second);
}

/**
 * @tc.name: FlagGetters001
 * @tc.desc: Test Extns flag getters return true default regardless of setters.
 * @tc.type: FUNC
 */
HWTEST_F(ExtnsTest, FlagGetters001, TestSize.Level1)
{
    Extns &extns = Extns::GetInstance();
    ASSERT_TRUE(extns.EXTNS_GetCallBackFlag());
    extns.EXTNS_SetConnectFlag(false);
    ASSERT_TRUE(extns.EXTNS_GetConnectFlag());
    extns.EXTNS_SetConnectFlag(true);
    ASSERT_TRUE(extns.EXTNS_GetConnectFlag());
    extns.EXTNS_SetDeactivateFlag(false);
    ASSERT_TRUE(extns.EXTNS_GetDeactivateFlag());
    extns.EXTNS_SetDeactivateFlag(true);
    ASSERT_TRUE(extns.EXTNS_GetDeactivateFlag());
}

/**
 * @tc.name: StatusApis001
 * @tc.desc: Test Extns status wrappers return NFA_STATUS_OK.
 * @tc.type: FUNC
 */
HWTEST_F(ExtnsTest, StatusApis001, TestSize.Level1)
{
    Extns &extns = Extns::GetInstance();
    tNFA_ACTIVATED activation{};
    ASSERT_TRUE(extns.EXTNS_Init(nullptr, nullptr) == NFA_STATUS_OK);
    ASSERT_TRUE(extns.EXTNS_MfcInit(activation) == NFA_STATUS_OK);
    ASSERT_TRUE(extns.EXTNS_MfcDisconnect() == NFA_STATUS_OK);
    ASSERT_TRUE(extns.EXTNS_MfcActivated() == NFA_STATUS_OK);
}

/**
 * @tc.name: StatusApis002
 * @tc.desc: Test Extns transceive/ndef wrappers return NFA_STATUS_OK.
 * @tc.type: FUNC
 */
HWTEST_F(ExtnsTest, StatusApis002, TestSize.Level1)
{
    Extns &extns = Extns::GetInstance();
    uint8_t data[] = {0x00, 0xA4, 0x04, 0x00};
    uint8_t *transceiveData = data;
    uint32_t transceiveDataLen = sizeof(data);
    ASSERT_TRUE(extns.EXTNS_MfcTransceive(data, sizeof(data)) == NFA_STATUS_OK);
    ASSERT_TRUE(extns.EXTNS_MfcCallBack(data, sizeof(data)) == NFA_STATUS_OK);
    ASSERT_TRUE(extns.EXTNS_CheckMfcResponse(&transceiveData, &transceiveDataLen) == NFA_STATUS_OK);
    ASSERT_TRUE(extns.EXTNS_MfcPresenceCheck() == NFA_STATUS_OK);
    ASSERT_TRUE(extns.EXTNS_GetPresenceCheckStatus() == NFA_STATUS_OK);
    ASSERT_TRUE(extns.EXTNS_MfcRegisterNDefTypeHandler(nullptr) == NFA_STATUS_OK);
    ASSERT_TRUE(extns.EXTNS_MfcReadNDef() == NFA_STATUS_OK);
    ASSERT_TRUE(extns.EXTNS_MfcCheckNDef() == NFA_STATUS_OK);
}

/**
 * @tc.name: Close001
 * @tc.desc: Test Extns Close keeps singleton usable.
 * @tc.type: FUNC
 */
HWTEST_F(ExtnsTest, Close001, TestSize.Level1)
{
    Extns &extns = Extns::GetInstance();
    extns.EXTNS_Close();
    ASSERT_TRUE(&extns == &Extns::GetInstance());
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
