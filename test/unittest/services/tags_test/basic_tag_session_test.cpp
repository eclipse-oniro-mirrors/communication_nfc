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

#include "basic_tag_session.h"
#include "loghelper.h"
#include "nfc_controller.h"
#include "nfc_sdk_common.h"
#include "tag_session_proxy.h"
#include "taginfo.h"

namespace OHOS {
namespace NFC {
namespace TEST {
    using namespace testing::ext;
    using namespace OHOS::NFC;
    using namespace OHOS::NFC::KITS;

    class BasicTagSessionTest : public testing::Test {
    public:
        static void SetUpTestCase();
        static void TearDownTestCase();
        void SetUp();
        void TearDown();
    };

void BasicTagSessionTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase BasicTagSessionTest." << std::endl;
}

void BasicTagSessionTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase BasicTagSessionTest." << std::endl;
}

void BasicTagSessionTest::SetUp()
{
    std::cout << " SetUp BasicTagSessionTest." << std::endl;
}

void BasicTagSessionTest::TearDown()
{
    std::cout << " TearDown BasicTagSessionTest." << std::endl;
}

/**
 * @tc.name: GetTagRfDiscId001
 * @tc.desc: Test BasicTagSessionTest GetTagRfDiscId.
 * @tc.type: FUNC
 */
HWTEST_F(BasicTagSessionTest, GetTagRfDiscId001, TestSize.Level1)
{
    std::shared_ptr<TagInfo> tagInfo = nullptr;
    TagTechnology tagTechnology = TagTechnology::NFC_INVALID_TECH;
    BasicTagSession basicTagSession{tagInfo, tagTechnology};
    int ret = basicTagSession.GetTagRfDiscId();
    ASSERT_TRUE(ret == ErrorCode::ERR_TAG_PARAMETERS);
}

/**
 * @tc.name: SetConnectedTagTech001
 * @tc.desc: Test BasicTagSessionTest SetConnectedTagTech.
 * @tc.type: FUNC
 */
HWTEST_F(BasicTagSessionTest, SetConnectedTagTech001, TestSize.Level1)
{
    std::vector<int> tagTechList;
    std::vector<AppExecFwk::PacMap> tagTechExtras;
    std::string tagUid = "123";
    int tagRfDiscId = 1;
    std::shared_ptr<TagInfo> tagInfo = std::make_shared<TagInfo>(tagTechList,
                                                                 tagTechExtras,
                                                                 tagUid,
                                                                 tagRfDiscId,
                                                                 nullptr);
    TagTechnology tagTechnology = TagTechnology::NFC_INVALID_TECH;
    BasicTagSession basicTagSession{tagInfo, tagTechnology};
    basicTagSession.SetConnectedTagTech(TagTechnology::NFC_INVALID_TECH);
    ASSERT_TRUE(tagInfo != nullptr);
}

/**
 * @tc.name: GetConnectedTagTech001
 * @tc.desc: Test BasicTagSessionTest GetConnectedTagTech.
 * @tc.type: FUNC
 */
HWTEST_F(BasicTagSessionTest, GetConnectedTagTech001, TestSize.Level1)
{
    std::shared_ptr<TagInfo> tagInfo = nullptr;
    TagTechnology tagTechnology = TagTechnology::NFC_INVALID_TECH;
    BasicTagSession basicTagSession{tagInfo, tagTechnology};
    KITS::TagTechnology ret = basicTagSession.GetConnectedTagTech();
    ASSERT_TRUE(ret == TagTechnology::NFC_INVALID_TECH);
}

/**
 * @tc.name: ResetTimeout001
 * @tc.desc: Test BasicTagSessionTest ResetTimeout.
 * @tc.type: FUNC
 */
HWTEST_F(BasicTagSessionTest, ResetTimeout001, TestSize.Level1)
{
    std::vector<int> tagTechList;
    std::vector<AppExecFwk::PacMap> tagTechExtras;
    std::string tagUid = "123";
    int tagRfDiscId = 1;
    std::shared_ptr<TagInfo> tagInfo = std::make_shared<TagInfo>(tagTechList,
                                                                 tagTechExtras,
                                                                 tagUid,
                                                                 tagRfDiscId,
                                                                 nullptr);
    TagTechnology tagTechnology = TagTechnology::NFC_INVALID_TECH;
    BasicTagSession basicTagSession{tagInfo, tagTechnology};
    basicTagSession.ResetTimeout();
    ASSERT_TRUE(tagInfo != nullptr);
}

/**
 * @tc.name: Connect001
 * @tc.desc: Test Connect without tag session proxy returns unbind.
 * @tc.type: FUNC
 */
HWTEST_F(BasicTagSessionTest, Connect001, TestSize.Level1)
{
    std::vector<int> tagTechList;
    std::vector<AppExecFwk::PacMap> tagTechExtras;
    std::string tagUid = "123";
    std::shared_ptr<TagInfo> tagInfo = std::make_shared<TagInfo>(tagTechList,
                                                                 tagTechExtras,
                                                                 tagUid,
                                                                 1,
                                                                 nullptr);
    BasicTagSession basicTagSession{tagInfo, TagTechnology::NFC_ISODEP_TECH};
    int ret = basicTagSession.Connect();
    ASSERT_TRUE(ret == ErrorCode::ERR_TAG_STATE_UNBIND);
}

/**
 * @tc.name: IsConnected001
 * @tc.desc: Test IsConnected returns false when session is not connected.
 * @tc.type: FUNC
 */
HWTEST_F(BasicTagSessionTest, IsConnected001, TestSize.Level1)
{
    std::shared_ptr<TagInfo> tagInfo = nullptr;
    BasicTagSession basicTagSession{tagInfo, TagTechnology::NFC_INVALID_TECH};
    ASSERT_TRUE(!basicTagSession.IsConnected());
}

/**
 * @tc.name: IsConnected002
 * @tc.desc: Test IsConnected returns false when tag session proxy is invalid.
 * @tc.type: FUNC
 */
HWTEST_F(BasicTagSessionTest, IsConnected002, TestSize.Level1)
{
    std::vector<int> tagTechList;
    std::vector<AppExecFwk::PacMap> tagTechExtras;
    std::string tagUid = "123";
    std::shared_ptr<TagInfo> tagInfo = std::make_shared<TagInfo>(tagTechList,
                                                                 tagTechExtras,
                                                                 tagUid,
                                                                 1,
                                                                 nullptr);
    BasicTagSession basicTagSession{tagInfo, TagTechnology::NFC_ISODEP_TECH};
    basicTagSession.isConnected_ = true;
    ASSERT_TRUE(!basicTagSession.IsConnected());
}

/**
 * @tc.name: Close001
 * @tc.desc: Test Close with valid tag info returns unbind without proxy.
 * @tc.type: FUNC
 */
HWTEST_F(BasicTagSessionTest, Close001, TestSize.Level1)
{
    std::vector<int> tagTechList;
    std::vector<AppExecFwk::PacMap> tagTechExtras;
    std::string tagUid = "123";
    std::shared_ptr<TagInfo> tagInfo = std::make_shared<TagInfo>(tagTechList,
                                                                 tagTechExtras,
                                                                 tagUid,
                                                                 1,
                                                                 nullptr);
    BasicTagSession basicTagSession{tagInfo, TagTechnology::NFC_ISODEP_TECH};
    int ret = basicTagSession.Close();
    ASSERT_TRUE(ret == ErrorCode::ERR_TAG_STATE_UNBIND);
}

/**
 * @tc.name: Close002
 * @tc.desc: Test Close with null tag info returns unbind.
 * @tc.type: FUNC
 */
HWTEST_F(BasicTagSessionTest, Close002, TestSize.Level1)
{
    std::shared_ptr<TagInfo> tagInfo = nullptr;
    BasicTagSession basicTagSession{tagInfo, TagTechnology::NFC_INVALID_TECH};
    int ret = basicTagSession.Close();
    ASSERT_TRUE(ret == ErrorCode::ERR_TAG_STATE_UNBIND);
}

/**
 * @tc.name: SetTimeout001
 * @tc.desc: Test SetTimeout returns unbind without proxy.
 * @tc.type: FUNC
 */
HWTEST_F(BasicTagSessionTest, SetTimeout001, TestSize.Level1)
{
    std::vector<int> tagTechList;
    std::vector<AppExecFwk::PacMap> tagTechExtras;
    std::string tagUid = "123";
    std::shared_ptr<TagInfo> tagInfo = std::make_shared<TagInfo>(tagTechList,
                                                                 tagTechExtras,
                                                                 tagUid,
                                                                 1,
                                                                 nullptr);
    BasicTagSession basicTagSession{tagInfo, TagTechnology::NFC_ISODEP_TECH};
    int ret = basicTagSession.SetTimeout(100);
    ASSERT_TRUE(ret == ErrorCode::ERR_TAG_STATE_UNBIND);
}

/**
 * @tc.name: GetTimeout001
 * @tc.desc: Test GetTimeout returns unbind without proxy.
 * @tc.type: FUNC
 */
HWTEST_F(BasicTagSessionTest, GetTimeout001, TestSize.Level1)
{
    std::vector<int> tagTechList;
    std::vector<AppExecFwk::PacMap> tagTechExtras;
    std::string tagUid = "123";
    std::shared_ptr<TagInfo> tagInfo = std::make_shared<TagInfo>(tagTechList,
                                                                 tagTechExtras,
                                                                 tagUid,
                                                                 1,
                                                                 nullptr);
    BasicTagSession basicTagSession{tagInfo, TagTechnology::NFC_ISODEP_TECH};
    int timeout = 0;
    int ret = basicTagSession.GetTimeout(timeout);
    ASSERT_TRUE(ret == ErrorCode::ERR_TAG_STATE_UNBIND);
}

/**
 * @tc.name: ResetTimeout002
 * @tc.desc: Test ResetTimeout returns directly with null tag info.
 * @tc.type: FUNC
 */
HWTEST_F(BasicTagSessionTest, ResetTimeout002, TestSize.Level1)
{
    std::shared_ptr<TagInfo> tagInfo = nullptr;
    BasicTagSession basicTagSession{tagInfo, TagTechnology::NFC_INVALID_TECH};
    basicTagSession.ResetTimeout();
    ASSERT_TRUE(tagInfo == nullptr);
}

/**
 * @tc.name: GetTagUid001
 * @tc.desc: Test GetTagUid returns empty string with null tag info.
 * @tc.type: FUNC
 */
HWTEST_F(BasicTagSessionTest, GetTagUid001, TestSize.Level1)
{
    std::shared_ptr<TagInfo> tagInfo = nullptr;
    BasicTagSession basicTagSession{tagInfo, TagTechnology::NFC_INVALID_TECH};
    ASSERT_TRUE(basicTagSession.GetTagUid() == "");
}

/**
 * @tc.name: GetTagUid002
 * @tc.desc: Test GetTagUid returns tag uid with valid tag info.
 * @tc.type: FUNC
 */
HWTEST_F(BasicTagSessionTest, GetTagUid002, TestSize.Level1)
{
    std::vector<int> tagTechList;
    std::vector<AppExecFwk::PacMap> tagTechExtras;
    std::string tagUid = "123";
    std::shared_ptr<TagInfo> tagInfo = std::make_shared<TagInfo>(tagTechList,
                                                                 tagTechExtras,
                                                                 tagUid,
                                                                 1,
                                                                 nullptr);
    BasicTagSession basicTagSession{tagInfo, TagTechnology::NFC_ISODEP_TECH};
    ASSERT_TRUE(basicTagSession.GetTagUid() == "123");
}

/**
 * @tc.name: SendCommand001
 * @tc.desc: Test SendCommand returns unbind without proxy.
 * @tc.type: FUNC
 */
HWTEST_F(BasicTagSessionTest, SendCommand001, TestSize.Level1)
{
    std::vector<int> tagTechList;
    std::vector<AppExecFwk::PacMap> tagTechExtras;
    std::string tagUid = "123";
    std::shared_ptr<TagInfo> tagInfo = std::make_shared<TagInfo>(tagTechList,
                                                                 tagTechExtras,
                                                                 tagUid,
                                                                 1,
                                                                 nullptr);
    BasicTagSession basicTagSession{tagInfo, TagTechnology::NFC_ISODEP_TECH};
    std::string hexRespData;
    int ret = basicTagSession.SendCommand("00A40000", true, hexRespData);
    ASSERT_TRUE(ret == ErrorCode::ERR_TAG_STATE_UNBIND);
}

/**
 * @tc.name: GetMaxSendCommandLength001
 * @tc.desc: Test GetMaxSendCommandLength returns parameters error with expired tag info.
 * @tc.type: FUNC
 */
HWTEST_F(BasicTagSessionTest, GetMaxSendCommandLength001, TestSize.Level1)
{
    std::vector<int> tagTechList;
    std::vector<AppExecFwk::PacMap> tagTechExtras;
    std::string tagUid = "123";
    std::shared_ptr<TagInfo> tagInfo = std::make_shared<TagInfo>(tagTechList,
                                                                 tagTechExtras,
                                                                 tagUid,
                                                                 1,
                                                                 nullptr);
    BasicTagSession basicTagSession{tagInfo, TagTechnology::NFC_ISODEP_TECH};
    basicTagSession.tagInfo_.reset();
    int maxSize = 0;
    int ret = basicTagSession.GetMaxSendCommandLength(maxSize);
    ASSERT_TRUE(ret == ErrorCode::ERR_TAG_PARAMETERS);
}

/**
 * @tc.name: GetMaxSendCommandLength002
 * @tc.desc: Test GetMaxSendCommandLength returns parameters error with invalid tech.
 * @tc.type: FUNC
 */
HWTEST_F(BasicTagSessionTest, GetMaxSendCommandLength002, TestSize.Level1)
{
    std::vector<int> tagTechList;
    std::vector<AppExecFwk::PacMap> tagTechExtras;
    std::string tagUid = "123";
    std::shared_ptr<TagInfo> tagInfo = std::make_shared<TagInfo>(tagTechList,
                                                                 tagTechExtras,
                                                                 tagUid,
                                                                 1,
                                                                 nullptr);
    BasicTagSession basicTagSession{tagInfo, TagTechnology::NFC_INVALID_TECH};
    int maxSize = 0;
    int ret = basicTagSession.GetMaxSendCommandLength(maxSize);
    ASSERT_TRUE(ret == ErrorCode::ERR_TAG_PARAMETERS);
}

/**
 * @tc.name: GetMaxSendCommandLength003
 * @tc.desc: Test GetMaxSendCommandLength returns unbind with valid tech but no proxy.
 * @tc.type: FUNC
 */
HWTEST_F(BasicTagSessionTest, GetMaxSendCommandLength003, TestSize.Level1)
{
    std::vector<int> tagTechList;
    std::vector<AppExecFwk::PacMap> tagTechExtras;
    std::string tagUid = "123";
    std::shared_ptr<TagInfo> tagInfo = std::make_shared<TagInfo>(tagTechList,
                                                                 tagTechExtras,
                                                                 tagUid,
                                                                 1,
                                                                 nullptr);
    BasicTagSession basicTagSession{tagInfo, TagTechnology::NFC_ISODEP_TECH};
    int maxSize = 0;
    int ret = basicTagSession.GetMaxSendCommandLength(maxSize);
    ASSERT_TRUE(ret == ErrorCode::ERR_TAG_STATE_UNBIND);
}

/**
 * @tc.name: GetTagRfDiscId002
 * @tc.desc: Test GetTagRfDiscId returns disc id with valid tag info.
 * @tc.type: FUNC
 */
HWTEST_F(BasicTagSessionTest, GetTagRfDiscId002, TestSize.Level1)
{
    std::vector<int> tagTechList;
    std::vector<AppExecFwk::PacMap> tagTechExtras;
    std::string tagUid = "123";
    std::shared_ptr<TagInfo> tagInfo = std::make_shared<TagInfo>(tagTechList,
                                                                 tagTechExtras,
                                                                 tagUid,
                                                                 1,
                                                                 nullptr);
    BasicTagSession basicTagSession{tagInfo, TagTechnology::NFC_ISODEP_TECH};
    ASSERT_TRUE(basicTagSession.GetTagRfDiscId() == 1);
}

/**
 * @tc.name: SetConnectedTagTech002
 * @tc.desc: Test SetConnectedTagTech updates connected tech with valid tag info.
 * @tc.type: FUNC
 */
HWTEST_F(BasicTagSessionTest, SetConnectedTagTech002, TestSize.Level1)
{
    std::vector<int> tagTechList;
    std::vector<AppExecFwk::PacMap> tagTechExtras;
    std::string tagUid = "123";
    std::shared_ptr<TagInfo> tagInfo = std::make_shared<TagInfo>(tagTechList,
                                                                 tagTechExtras,
                                                                 tagUid,
                                                                 1,
                                                                 nullptr);
    BasicTagSession basicTagSession{tagInfo, TagTechnology::NFC_ISODEP_TECH};
    basicTagSession.SetConnectedTagTech(TagTechnology::NFC_ISODEP_TECH);
    ASSERT_TRUE(basicTagSession.GetConnectedTagTech() == TagTechnology::NFC_ISODEP_TECH);
}

/**
 * @tc.name: GetConnectedTagTech002
 * @tc.desc: Test GetConnectedTagTech returns default tech with valid tag info.
 * @tc.type: FUNC
 */
HWTEST_F(BasicTagSessionTest, GetConnectedTagTech002, TestSize.Level1)
{
    std::vector<int> tagTechList;
    std::vector<AppExecFwk::PacMap> tagTechExtras;
    std::string tagUid = "123";
    std::shared_ptr<TagInfo> tagInfo = std::make_shared<TagInfo>(tagTechList,
                                                                 tagTechExtras,
                                                                 tagUid,
                                                                 1,
                                                                 nullptr);
    BasicTagSession basicTagSession{tagInfo, TagTechnology::NFC_ISODEP_TECH};
    ASSERT_TRUE(basicTagSession.GetConnectedTagTech() == TagTechnology::NFC_INVALID_TECH);
}
}
}
}