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
using namespace OHOS::NFC;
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
 * @tc.desc: Test Extns GetInstance return same singleton.
 * @tc.type: FUNC
 */
HWTEST_F(ExtnsTest, GetInstance001, TestSize.Level1)
{
    Extns &instance = Extns::GetInstance();
    Extns &instance2 = Extns::GetInstance();
    ASSERT_TRUE(&instance == &instance2);
}

/**
 * @tc.name: ConnectDeactivateFlag001
 * @tc.desc: Test Extns connect and deactivate flag getters stay true.
 * @tc.type: FUNC
 */
HWTEST_F(ExtnsTest, ConnectDeactivateFlag001, TestSize.Level1)
{
    Extns &instance = Extns::GetInstance();
    ASSERT_TRUE(instance.EXTNS_GetCallBackFlag() == true);
    instance.EXTNS_SetConnectFlag(false);
    bool connectFlag = instance.EXTNS_GetConnectFlag();
    ASSERT_TRUE(connectFlag == true);
    instance.EXTNS_SetConnectFlag(true);
    connectFlag = instance.EXTNS_GetConnectFlag();
    ASSERT_TRUE(connectFlag == true);
    instance.EXTNS_SetDeactivateFlag(false);
    bool deactivateFlag = instance.EXTNS_GetDeactivateFlag();
    ASSERT_TRUE(deactivateFlag == true);
    instance.EXTNS_SetDeactivateFlag(true);
    deactivateFlag = instance.EXTNS_GetDeactivateFlag();
    ASSERT_TRUE(deactivateFlag == true);
}

/**
 * @tc.name: InitClose001
 * @tc.desc: Test Extns Init MfcInit and Close return status ok.
 * @tc.type: FUNC
 */
HWTEST_F(ExtnsTest, InitClose001, TestSize.Level1)
{
    Extns &instance = Extns::GetInstance();
    tNFA_ACTIVATED activationData {};
    tNFA_STATUS initRet = instance.EXTNS_Init(nullptr, nullptr);
    ASSERT_TRUE(initRet == NFA_STATUS_OK);
    tNFA_STATUS mfcInitRet = instance.EXTNS_MfcInit(activationData);
    ASSERT_TRUE(mfcInitRet == NFA_STATUS_OK);
    instance.EXTNS_Close();
    ASSERT_TRUE(&instance == &Extns::GetInstance());
}

/**
 * @tc.name: MfcStatusApis001
 * @tc.desc: Test Extns mfc status wrappers return status ok.
 * @tc.type: FUNC
 */
HWTEST_F(ExtnsTest, MfcStatusApis001, TestSize.Level1)
{
    Extns &instance = Extns::GetInstance();
    ASSERT_TRUE(instance.EXTNS_MfcDisconnect() == NFA_STATUS_OK);
    ASSERT_TRUE(instance.EXTNS_MfcActivated() == NFA_STATUS_OK);
    ASSERT_TRUE(instance.EXTNS_MfcPresenceCheck() == NFA_STATUS_OK);
    ASSERT_TRUE(instance.EXTNS_GetPresenceCheckStatus() == NFA_STATUS_OK);
    ASSERT_TRUE(instance.EXTNS_MfcRegisterNDefTypeHandler(nullptr) == NFA_STATUS_OK);
    ASSERT_TRUE(instance.EXTNS_MfcReadNDef() == NFA_STATUS_OK);
    ASSERT_TRUE(instance.EXTNS_MfcCheckNDef() == NFA_STATUS_OK);
}

/**
 * @tc.name: MfcDataApis001
 * @tc.desc: Test Extns mfc data wrappers return status ok.
 * @tc.type: FUNC
 */
HWTEST_F(ExtnsTest, MfcDataApis001, TestSize.Level1)
{
    Extns &instance = Extns::GetInstance();
    uint8_t data[] = {0x00, 0xA4, 0x04, 0x00};
    uint32_t dataLen = sizeof(data);
    uint8_t *responseData = data;
    uint32_t responseDataLen = dataLen;
    ASSERT_TRUE(instance.EXTNS_MfcTransceive(data, dataLen) == NFA_STATUS_OK);
    ASSERT_TRUE(instance.EXTNS_MfcCallBack(data, dataLen) == NFA_STATUS_OK);
    ASSERT_TRUE(instance.EXTNS_CheckMfcResponse(&responseData, &responseDataLen) == NFA_STATUS_OK);
}
}
}
}
