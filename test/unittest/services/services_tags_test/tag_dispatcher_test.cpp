/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include "nfc_controller.h"
#include "nfc_controller_impl.h"
#include "nfc_controller_stub.h"
#include "indef_msg_callback.h"
#include "inci_tag_interface.h"
#include "ndef_message.h"
#include "nfc_sdk_common.h"
#include "nfc_service_ipc_interface_code.h"
#include "nfc_service_tdd.h"
#include "nfc_permission_checker.h"
#include "tag_dispatcher.h"
#include "tag_session.h"
#include "tag_ability_dispatcher.h"
#include "ndef_har_data_parser.h"

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC;

std::vector<int> tagTechList = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
std::vector<int> tagRfDiscIdList = {0, 1, 2};
std::vector<int> tagActivatedProtocols = {0x04};
std::string tagUid = "5B7FCFA9";
std::vector<std::string> tagPollBytes = {"00", "01", "02", "03", "04", "05", "06", "07", "08", "09", "0A", "0B",
    "0C", "0D", "0E", "0F", "10", "11"};
std::vector<std::string> tagActivatedBytes = tagPollBytes;
int g_connectedTechIndex = 0;
static const int g_testTagRfId = 1;

class DispatcherTestNciTagInterface : public NCI::INciTagInterface {
public:
    void SetTagListener(std::weak_ptr<ITagListener> listener) override
    {
        (void)listener;
    }

    std::vector<int> GetTechList(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        std::vector<int> techList;
        techList.push_back(static_cast<int>(KITS::TagTechnology::NFC_ISODEP_TECH));
        return techList;
    }

    uint32_t GetConnectedTech(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return static_cast<uint32_t>(KITS::TagTechnology::NFC_ISODEP_TECH);
    }

    std::vector<AppExecFwk::PacMap> GetTechExtrasData(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return {};
    }

    std::string GetTagUid(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return "04A2B3C4";
    }

    bool Connect(uint32_t tagDiscId, uint32_t technology) override
    {
        (void)tagDiscId;
        (void)technology;
        return true;
    }

    bool Disconnect(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return true;
    }

    bool Reconnect(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return true;
    }

    int Transceive(uint32_t tagDiscId, const std::string& command, std::string& response) override
    {
        (void)tagDiscId;
        (void)command;
        (void)response;
        return 0;
    }

    std::string ReadNdef(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return "";
    }

    std::string FindNdefTech(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return "";
    }

    bool WriteNdef(uint32_t tagDiscId, const std::string& command) override
    {
        (void)tagDiscId;
        (void)command;
        return false;
    }

    bool FormatNdef(uint32_t tagDiscId, const std::string& key) override
    {
        (void)tagDiscId;
        (void)key;
        return false;
    }

    bool CanMakeReadOnly(uint32_t ndefType) override
    {
        (void)ndefType;
        return false;
    }

    bool SetNdefReadOnly(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return false;
    }

    bool DetectNdefInfo(uint32_t tagDiscId, std::vector<int>& ndefInfo) override
    {
        (void)tagDiscId;
        (void)ndefInfo;
        return false;
    }

    bool IsTagFieldOn(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
        return false;
    }

    void StartFieldOnChecking(uint32_t tagDiscId, uint32_t delayedMs) override
    {
        (void)tagDiscId;
        (void)delayedMs;
    }

    void StopFieldChecking() override {}

    void SetTimeout(uint32_t tagDiscId, uint32_t timeout, uint32_t technology) override
    {
        (void)tagDiscId;
        (void)timeout;
        (void)technology;
    }

    void GetTimeout(uint32_t tagDiscId, uint32_t &timeout, uint32_t technology) override
    {
        (void)tagDiscId;
        (void)timeout;
        (void)technology;
    }

    void ResetTimeout(uint32_t tagDiscId) override
    {
        (void)tagDiscId;
    }

    uint32_t GetIsoDepMaxTransceiveLength() override
    {
        return 0xFEFF;
    }

    bool IsExtendedLengthApduSupported() override
    {
        return false;
    }

    uint16_t GetTechMaskFromTechList(const std::vector<uint32_t> &discTech) override
    {
        (void)discTech;
        return 0;
    }

    bool VendorParseHarPackage(std::vector<std::string> &harPackages, const std::string &uri,
        std::string &vendorPackage) override
    {
        (void)harPackages;
        (void)uri;
        (void)vendorPackage;
        return false;
    }

    std::string GetVendorInfo(uint16_t type) override
    {
        (void)type;
        return "";
    }

#ifdef VENDOR_APPLICATIONS_ENABLED
    bool IsVendorProcess(const std::string &appBundleName) override
    {
        (void)appBundleName;
        return false;
    }
#endif
};

class DispatcherTestNdefCallback : public INdefMsgCallback {
public:
    bool OnNdefMsgDiscovered(const std::string &tagUid, const std::string &ndef, const std::string &payload,
        int ndefMsgType, KITS::TagInfoParcelable* tagInfo) override
    {
        (void)tagUid;
        (void)ndef;
        (void)payload;
        (void)ndefMsgType;
        return tagInfo != nullptr;
    }

    OHOS::sptr<OHOS::IRemoteObject> AsObject() override
    {
        return nullptr;
    }
};

class TagDispatcherTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
public:
    static constexpr const auto TEST_INDEX_1 = 0;
    static constexpr const auto TEST_INDEX_2 = 1;
};

void TagDispatcherTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase TagDispatcherTest." << std::endl;
}

void TagDispatcherTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase TagDispatcherTest." << std::endl;
}

void TagDispatcherTest::SetUp()
{
    std::cout << " SetUp TagDispatcherTest." << std::endl;
}

void TagDispatcherTest::TearDown()
{
    std::cout << " TearDown TagDispatcherTest." << std::endl;
}

/**
 * @tc.name: HandleTagFound001
 * @tc.desc: Test TagSession HandleTagFound.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, HandleTagFound001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->HandleTagFound(g_testTagRfId);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: HandleTagFound002
 * @tc.desc: Test TagSession HandleTagFound.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, HandleTagFound002, TestSize.Level1)
{
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(nullptr);
    tagDispatcher->HandleTagFound(g_testTagRfId);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: HandleTagFound003
 * @tc.desc: Test TagSession HandleTagFound.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, HandleTagFound003, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->HandleTagFound(g_testTagRfId);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: OnNotificationButtonClicked001
 * @tc.desc: Test TagSession OnNotificationButtonClicked.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, OnNotificationButtonClicked001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service;
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->OnNotificationButtonClicked(114003);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: OnNotificationButtonClicked002
 * @tc.desc: Test TagSession OnNotificationButtonClicked.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, OnNotificationButtonClicked002, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->OnNotificationButtonClicked(114003);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: OnNotificationButtonClicked003
 * @tc.desc: Test TagSession OnNotificationButtonClicked.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, OnNotificationButtonClicked003, TestSize.Level1)
{
    std::shared_ptr<NfcService> service;
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->OnNotificationButtonClicked(114000);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: OnNotificationButtonClicked004
 * @tc.desc: Test TagSession OnNotificationButtonClicked.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, OnNotificationButtonClicked004, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->OnNotificationButtonClicked(114000);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: OnNotificationButtonClicked005
 * @tc.desc: Test TagSession OnNotificationButtonClicked.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, OnNotificationButtonClicked005, TestSize.Level1)
{
    std::shared_ptr<NfcService> service;
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->OnNotificationButtonClicked(114006);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: OnNotificationButtonClicked006
 * @tc.desc: Test TagSession OnNotificationButtonClicked.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, OnNotificationButtonClicked006, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->OnNotificationButtonClicked(114006);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: OnNotificationButtonClicked007
 * @tc.desc: Test TagSession OnNotificationButtonClicked.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, OnNotificationButtonClicked007, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->OnNotificationButtonClicked(114006);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: DispatchAbilitySingleApp001
 * @tc.desc: Test TagSession DispatchAbilitySingleApp.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, DispatchAbilitySingleApp001, TestSize.Level1)
{
    AppExecFwk::ElementName element;
    std::vector<AppExecFwk::PacMap> tagTechExtras;
    AppExecFwk::PacMap tagTechExtrasData;
    AppExecFwk::PacMap isoDepExtrasData;
    tagTechExtras.push_back(tagTechExtrasData);
    tagTechExtras.push_back(isoDepExtrasData);
    int tagRfDiscId = TEST_INDEX_2;
    std::shared_ptr<KITS::TagInfo> tagInfo = std::make_shared<KITS::TagInfo>(tagTechList, tagTechExtras, tagUid,
        tagRfDiscId, nullptr);
    std::shared_ptr<NFC::TAG::TagAbilityDispatcher> tagAbilityDispatcher =
        std::make_shared<NFC::TAG::TagAbilityDispatcher>();
    AAFwk::Want want;
    want.SetAction(KITS::ACTION_TAG_FOUND);
    want.SetElement(element);
    tagAbilityDispatcher->DispatchTagAbility(tagInfo, nullptr);
    tagAbilityDispatcher->DispatchAbilitySingleApp(want);
    ASSERT_TRUE(element.GetBundleName() == "");
}

/**
 * @tc.name: StartNotepadAbility
 * @tc.desc: Test TagSession StartNotepadAbility.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, StartNotepadAbility, TestSize.Level1)
{
    std::shared_ptr<NFC::TAG::TagAbilityDispatcher> tagAbilityDispatcher =
        std::make_shared<NFC::TAG::TagAbilityDispatcher>();
    ASSERT_TRUE(!tagAbilityDispatcher->StartNotepadAbility(""));
}

/**
 * @tc.name: DispatchAbilityMultiApp001
 * @tc.desc: Test TagSession DispatchAbilityMultiApp.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, DispatchAbilityMultiApp001, TestSize.Level1)
{
    AppExecFwk::ElementName element;
    element.SetBundleName(KITS::ACTION_TAG_FOUND);
    std::vector<AppExecFwk::PacMap> tagTechExtras;
    AppExecFwk::PacMap tagTechExtrasData;
    AppExecFwk::PacMap isoDepExtrasData;
    tagTechExtras.push_back(tagTechExtrasData);
    tagTechExtras.push_back(isoDepExtrasData);
    int tagRfDiscId = TEST_INDEX_2;
    std::shared_ptr<KITS::TagInfo> tagInfo = std::make_shared<KITS::TagInfo>(tagTechList, tagTechExtras, tagUid,
        tagRfDiscId, nullptr);
    std::shared_ptr<NFC::TAG::TagAbilityDispatcher> tagAbilityDispatcher =
        std::make_shared<NFC::TAG::TagAbilityDispatcher>();
    AAFwk::Want want;
    want.SetAction(KITS::ACTION_TAG_FOUND);
    want.SetElement(element);
    tagAbilityDispatcher->DispatchTagAbility(tagInfo, nullptr);
    tagAbilityDispatcher->DispatchAbilityMultiApp(tagInfo, want);
    ASSERT_TRUE(element.GetBundleName() == KITS::ACTION_TAG_FOUND);
}

/**
 * @tc.name: HandleNdefDispatch001
 * @tc.desc: Test TagSession HandleNdefDispatch.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, HandleNdefDispatch001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    uint32_t tagDiscId = 0;
    std::string msg = "";
    tagDispatcher->HandleNdefDispatch(tagDiscId, msg);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: HandleNdefDispatch002
 * @tc.desc: Test TagSession HandleNdefDispatch.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, HandleNdefDispatch002, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    uint32_t tagDiscId = 0;
    std::string msg = "";
    tagDispatcher->HandleNdefDispatch(tagDiscId, msg);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: PublishTagNotification
 * @tc.desc: Test TagSession PublishTagNotification.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, PublishTagNotification, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    uint32_t tagDiscId = 0;
    bool isIsoDep = false;
    tagDispatcher->PublishTagNotification(tagDiscId, isIsoDep);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: GetTagInfoFromTag001
 * @tc.desc: Test TagSession GetTagInfoFromTag.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, GetTagInfoFromTag001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    uint32_t tagDiscId = 0;
    std::shared_ptr<KITS::TagInfo> tagInfo = tagDispatcher->GetTagInfoFromTag(tagDiscId);
    ASSERT_TRUE(tagInfo != nullptr);
}

/**
 * @tc.name: GetTagInfoParcelableFromTag001
 * @tc.desc: Test TagSession GetTagInfoParcelableFromTag.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, GetTagInfoParcelableFromTag001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    uint32_t tagDiscId = 0;
    tagDispatcher->GetTagInfoParcelableFromTag(tagDiscId);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: GetTagInfoParcelableFromTag002
 * @tc.desc: Test TagSession GetTagInfoParcelableFromTag.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, GetTagInfoParcelableFromTag002, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    uint32_t tagDiscId = 0;
    tagDispatcher->GetTagInfoParcelableFromTag(tagDiscId);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: ParseNdefInfo001
 * @tc.desc: Test TagSession ParseNdefInfo.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, ParseNdefInfo001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    std::string ndefMsg = "test";
    std::shared_ptr<KITS::NdefMessage> ndefMessage = KITS::NdefMessage::GetNdefMessage(ndefMsg);
    std::string ndefInfo = tagDispatcher->ParseNdefInfo(ndefMessage);
    ASSERT_TRUE(ndefInfo == "");
}

/**
 * @tc.name: IsAllowedVibrator
 * @tc.desc: Test TagSession IsAllowedVibrator.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, IsAllowedVibrator, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    bool isAllowed = tagDispatcher->IsAllowedVibrator(TAG::DISPATCH_FOREGROUND);
    ASSERT_TRUE(isAllowed);
}

/**
 * @tc.name: IsAllowedVibrator002
 * @tc.desc: Test TagDispatcher IsAllowedVibrator with unknown dispatch result.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, IsAllowedVibrator002, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    bool isAllowed = tagDispatcher->IsAllowedVibrator(TAG::DISPATCH_UNKNOWN);
    ASSERT_TRUE(isAllowed == true);
}

/**
 * @tc.name: GetFieldOnCheckInterval001
 * @tc.desc: Test TagDispatcher GetFieldOnCheckInterval with custom interval.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, GetFieldOnCheckInterval001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->SetFieldCheckInterval(100);
    int interval = tagDispatcher->GetFieldOnCheckInterval();
    ASSERT_TRUE(interval == 100);
    tagDispatcher->SetFieldCheckInterval(0);
}

/**
 * @tc.name: GetFieldOnCheckInterval002
 * @tc.desc: Test TagDispatcher GetFieldOnCheckInterval with iso dep tag.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, GetFieldOnCheckInterval002, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    bool savedIsIsoDep = tagDispatcher->isIsoDep_;
    tagDispatcher->isIsoDep_ = true;
    int interval = tagDispatcher->GetFieldOnCheckInterval();
    ASSERT_TRUE(interval == NFC::TAG::TagDispatcher::DEFAULT_ISO_DEP_FIELD_ON_CHECK_DURATION);
    tagDispatcher->isIsoDep_ = savedIsIsoDep;
}

/**
 * @tc.name: GetFieldOnCheckInterval003
 * @tc.desc: Test TagDispatcher GetFieldOnCheckInterval with default duration.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, GetFieldOnCheckInterval003, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    int interval = tagDispatcher->GetFieldOnCheckInterval();
    ASSERT_TRUE(interval == NFC::TAG::TagDispatcher::DEFAULT_FIELD_ON_CHECK_DURATION);
}

/**
 * @tc.name: IsSkipNdefCheck001
 * @tc.desc: Test TagDispatcher IsSkipNdefCheck with nullptr service.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, IsSkipNdefCheck001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service;
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    bool isSkip = tagDispatcher->IsSkipNdefCheck();
    ASSERT_TRUE(isSkip == false);
}

/**
 * @tc.name: IsSkipNdefCheck002
 * @tc.desc: Test TagDispatcher IsSkipNdefCheck with uninitialized service.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, IsSkipNdefCheck002, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    bool isSkip = tagDispatcher->IsSkipNdefCheck();
    ASSERT_TRUE(isSkip == false);
}

/**
 * @tc.name: IsSkipNdefCheck003
 * @tc.desc: Test TagDispatcher IsSkipNdefCheck with default tech mask.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, IsSkipNdefCheck003, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    bool isSkip = tagDispatcher->IsSkipNdefCheck();
    ASSERT_TRUE(isSkip == false);
}

/**
 * @tc.name: IsSkipNdefCheck004
 * @tc.desc: Test TagDispatcher IsSkipNdefCheck with skip ndef tech mask.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, IsSkipNdefCheck004, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    std::shared_ptr<NfcPollingParams> pollingParams =
        service->GetNfcPollingManager().lock()->GetPollingParameters();
    uint16_t savedMask = pollingParams->GetTechMask();
    pollingParams->SetTechMask(KITS::SKIP_NDEF_CHECK_TECH_MASK);
    bool isSkip = tagDispatcher->IsSkipNdefCheck();
    ASSERT_TRUE(isSkip == true);
    pollingParams->SetTechMask(savedMask);
}

/**
 * @tc.name: ParseNdefInfo002
 * @tc.desc: Test TagDispatcher ParseNdefInfo with empty ndef message.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, ParseNdefInfo002, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    std::shared_ptr<KITS::NdefMessage> ndefMessage =
        std::make_shared<KITS::NdefMessage>(std::vector<std::shared_ptr<KITS::NdefRecord>>());
    std::string ndefInfo = tagDispatcher->ParseNdefInfo(ndefMessage);
    ASSERT_TRUE(ndefInfo == "");
}

/**
 * @tc.name: ParseNdefInfo003
 * @tc.desc: Test TagDispatcher ParseNdefInfo skip null record.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, ParseNdefInfo003, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    std::vector<std::shared_ptr<KITS::NdefRecord>> records;
    records.push_back(nullptr);
    std::shared_ptr<KITS::NdefMessage> ndefMessage = std::make_shared<KITS::NdefMessage>(records);
    std::string ndefInfo = tagDispatcher->ParseNdefInfo(ndefMessage);
    ASSERT_TRUE(ndefInfo == "1|");
}

/**
 * @tc.name: ParseNdefInfo004
 * @tc.desc: Test TagDispatcher ParseNdefInfo parse short uri record.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, ParseNdefInfo004, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    std::vector<std::shared_ptr<KITS::NdefRecord>> records;
    records.push_back(KITS::NdefMessage::MakeUriRecord("http://www.example.com"));
    std::shared_ptr<KITS::NdefMessage> ndefMessage = std::make_shared<KITS::NdefMessage>(records);
    std::string ndefInfo = tagDispatcher->ParseNdefInfo(ndefMessage);
    ASSERT_TRUE(ndefInfo.length() > 0);
    ASSERT_TRUE(ndefInfo.find("1|") == 0);
}

/**
 * @tc.name: ParseNdefInfo005
 * @tc.desc: Test TagDispatcher ParseNdefInfo truncate long payload.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, ParseNdefInfo005, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    std::vector<std::shared_ptr<KITS::NdefRecord>> records;
    records.push_back(KITS::NdefMessage::MakeUriRecord(std::string(100, 'a')));
    std::shared_ptr<KITS::NdefMessage> ndefMessage = std::make_shared<KITS::NdefMessage>(records);
    std::string ndefInfo = tagDispatcher->ParseNdefInfo(ndefMessage);
    ASSERT_TRUE(ndefInfo.find(std::string(60, 'a')) == std::string::npos);
}

/**
 * @tc.name: HandleNdefDispatch003
 * @tc.desc: Test TagDispatcher HandleNdefDispatch return callback result.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, HandleNdefDispatch003, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->ndefCbRes_ = true;
    std::string msg = "";
    uint16_t ret = tagDispatcher->HandleNdefDispatch(0, msg);
    ASSERT_TRUE(ret == TAG::DISPATCH_CALLBACK);
}

/**
 * @tc.name: HandleNdefDispatch004
 * @tc.desc: Test TagDispatcher HandleNdefDispatch with non empty msg.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, HandleNdefDispatch004, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    std::string msg = "test";
    uint16_t ret = tagDispatcher->HandleNdefDispatch(0, msg);
    ASSERT_TRUE(ret == TAG::DISPATCH_UNKNOWN);
}

/**
 * @tc.name: HandleTagDispatch001
 * @tc.desc: Test TagDispatcher HandleTagDispatch with nullptr service.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, HandleTagDispatch001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service;
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    std::string ndefMsg = "";
    bool isNtfPublished = false;
    uint16_t ret = tagDispatcher->HandleTagDispatch(ndefMsg, nullptr, nullptr, 0, isNtfPublished);
    ASSERT_TRUE(ret == TAG::DISPATCH_UNKNOWN);
}

/**
 * @tc.name: HandleTagDispatch002
 * @tc.desc: Test TagDispatcher HandleTagDispatch reconnect without ndef message.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, HandleTagDispatch002, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->nciTagProxy_ =
        std::shared_ptr<NCI::INciTagInterface>(new DispatcherTestNciTagInterface());
    std::string ndefMsg = "";
    bool isNtfPublished = false;
    uint16_t ret = tagDispatcher->HandleTagDispatch(ndefMsg, nullptr, nullptr, g_testTagRfId, isNtfPublished);
    ASSERT_TRUE(ret == TAG::DISPATCH_UNKNOWN_TAG);
}

/**
 * @tc.name: HandleTagDispatch003
 * @tc.desc: Test TagDispatcher HandleTagDispatch skip reconnect with ndef message.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, HandleTagDispatch003, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->nciTagProxy_ =
        std::shared_ptr<NCI::INciTagInterface>(new DispatcherTestNciTagInterface());
    std::string ndefMsg = "";
    std::shared_ptr<KITS::NdefMessage> ndefMessage =
        std::make_shared<KITS::NdefMessage>(std::vector<std::shared_ptr<KITS::NdefRecord>>());
    bool isNtfPublished = false;
    uint16_t ret = tagDispatcher->HandleTagDispatch(ndefMsg, ndefMessage, nullptr, g_testTagRfId, isNtfPublished);
    ASSERT_TRUE(ret == TAG::DISPATCH_UNKNOWN_TAG);
}

/**
 * @tc.name: HandleTagFound004
 * @tc.desc: Test TagDispatcher HandleTagFound with iso dep connected tech.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, HandleTagFound004, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->nciTagProxy_ =
        std::shared_ptr<NCI::INciTagInterface>(new DispatcherTestNciTagInterface());
    tagDispatcher->HandleTagFound(g_testTagRfId);
    ASSERT_TRUE(tagDispatcher->isIsoDep_ == true);
}

/**
 * @tc.name: SendTagInfoToVendor001
 * @tc.desc: Test TagDispatcher SendTagInfoToVendor with nullptr service.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, SendTagInfoToVendor001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service;
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->SendTagInfoToVendor(0, 0, 0, nullptr, TAG::DISPATCH_UNKNOWN);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: SendTagInfoToVendor002
 * @tc.desc: Test TagDispatcher SendTagInfoToVendor with foreground dispatch result.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, SendTagInfoToVendor002, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->SendTagInfoToVendor(0, 0, 0, nullptr, TAG::DISPATCH_FOREGROUND);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: SendTagInfoToVendor003
 * @tc.desc: Test TagDispatcher SendTagInfoToVendor with reader mode dispatch result.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, SendTagInfoToVendor003, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->SendTagInfoToVendor(0, 0, 0, nullptr, TAG::DISPATCH_READERMODE);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: HandleOnNdefMsgDiscovered001
 * @tc.desc: Test TagDispatcher HandleOnNdefMsgDiscovered with null tag info.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, HandleOnNdefMsgDiscovered001, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    sptr<INdefMsgCallback> callback = new DispatcherTestNdefCallback();
    tagDispatcher->RegNdefMsgCb(callback);
    tagDispatcher->HandleOnNdefMsgDiscovered("uid", "", "", 0, g_testTagRfId);
    ASSERT_TRUE(tagDispatcher->ndefCbRes_ == false);
}

/**
 * @tc.name: HandleOnNdefMsgDiscovered002
 * @tc.desc: Test TagDispatcher HandleOnNdefMsgDiscovered invoke registered callback.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, HandleOnNdefMsgDiscovered002, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->nciTagProxy_ =
        std::shared_ptr<NCI::INciTagInterface>(new DispatcherTestNciTagInterface());
    sptr<INdefMsgCallback> callback = new DispatcherTestNdefCallback();
    tagDispatcher->RegNdefMsgCb(callback);
    tagDispatcher->HandleOnNdefMsgDiscovered("uid", "", "", 0, g_testTagRfId);
    ASSERT_TRUE(tagDispatcher->ndefCbRes_ == true);
}

/**
 * @tc.name: StartVibratorOnce002
 * @tc.desc: Test TagDispatcher StartVibratorOnce skip with ndef callback result.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, StartVibratorOnce002, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->ndefCbRes_ = true;
    tagDispatcher->StartVibratorOnce(false);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: OnNotificationButtonClicked008
 * @tc.desc: Test TagDispatcher OnNotificationButtonClicked wifi id with service.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, OnNotificationButtonClicked008, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->OnNotificationButtonClicked(114002);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: OnNotificationButtonClicked009
 * @tc.desc: Test TagDispatcher OnNotificationButtonClicked wifi id without service.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, OnNotificationButtonClicked009, TestSize.Level1)
{
    std::shared_ptr<NfcService> service;
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->OnNotificationButtonClicked(114002);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: OnNotificationButtonClicked010
 * @tc.desc: Test TagDispatcher OnNotificationButtonClicked bt id with service.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, OnNotificationButtonClicked010, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->OnNotificationButtonClicked(114001);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: OnNotificationButtonClicked011
 * @tc.desc: Test TagDispatcher OnNotificationButtonClicked bt id without service.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, OnNotificationButtonClicked011, TestSize.Level1)
{
    std::shared_ptr<NfcService> service;
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->OnNotificationButtonClicked(114001);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: OnNotificationButtonClicked012
 * @tc.desc: Test TagDispatcher OnNotificationButtonClicked with unknown id.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, OnNotificationButtonClicked012, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->OnNotificationButtonClicked(9999);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: OnNotificationButtonClicked013
 * @tc.desc: Test TagDispatcher OnNotificationButtonClicked text id with service.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, OnNotificationButtonClicked013, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->OnNotificationButtonClicked(114007);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: OnNotificationButtonClicked014
 * @tc.desc: Test TagDispatcher OnNotificationButtonClicked text id without service.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, OnNotificationButtonClicked014, TestSize.Level1)
{
    std::shared_ptr<NfcService> service;
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    tagDispatcher->OnNotificationButtonClicked(114007);
    ASSERT_TRUE(tagDispatcher != nullptr);
}

/**
 * @tc.name: PublishTagNotification002
 * @tc.desc: Test TagDispatcher PublishTagNotification with iso dep tag.
 * @tc.type: FUNC
 */
HWTEST_F(TagDispatcherTest, PublishTagNotification002, TestSize.Level1)
{
    std::shared_ptr<NfcService> service = std::make_shared<NfcService>();
    service->Initialize();
    std::shared_ptr<NFC::TAG::TagDispatcher> tagDispatcher = std::make_shared<NFC::TAG::TagDispatcher>(service);
    uint16_t ret = tagDispatcher->PublishTagNotification(g_testTagRfId, true);
    ASSERT_TRUE(ret == TAG::DISPATCH_UNKNOWN_TAG);
}
}
}
}
