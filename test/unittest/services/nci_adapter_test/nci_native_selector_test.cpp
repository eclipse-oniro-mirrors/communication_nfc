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
#include <dlfcn.h>
#include <memory>
#include <string>

#include "nci_native_adapter_default.h"
#define private public
#include "nci_adapter/nci_native_selector.h"
#undef private

namespace OHOS {
namespace NFC {
namespace TEST {
using namespace testing::ext;
using namespace OHOS::NFC::NCI;

class NciNativeSelectorTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp();
    void TearDown();
};

void NciNativeSelectorTest::SetUpTestCase()
{
    std::cout << " SetUpTestCase NciNativeSelectorTest." << std::endl;
}

void NciNativeSelectorTest::TearDownTestCase()
{
    std::cout << " TearDownTestCase NciNativeSelectorTest." << std::endl;
}

void NciNativeSelectorTest::SetUp()
{
    std::cout << " SetUp NciNativeSelectorTest." << std::endl;
}

void NciNativeSelectorTest::TearDown()
{
    std::cout << " TearDown NciNativeSelectorTest." << std::endl;
}

/**
 * @tc.name: LoadLibEmptyPath001
 * @tc.desc: Test NciLibsLoader rejects empty library path.
 * @tc.type: FUNC
 */
HWTEST_F(NciNativeSelectorTest, LoadLibEmptyPath001, TestSize.Level1)
{
    NciNativeSelector::NciLibsLoader loader;
    loader.libPath_ = "";
    ASSERT_FALSE(loader.LoadLib());
}

/**
 * @tc.name: LoadLibInvalidPath001
 * @tc.desc: Test NciLibsLoader fails when dlopen cannot resolve the library.
 * @tc.type: FUNC
 */
HWTEST_F(NciNativeSelectorTest, LoadLibInvalidPath001, TestSize.Level1)
{
    NciNativeSelector::NciLibsLoader loader;
    loader.libPath_ = "/nonexistent/opencode/libnci_missing.z.so";
    ASSERT_FALSE(loader.LoadLib());
}

/**
 * @tc.name: CloseLibNoHandle001
 * @tc.desc: Test NciLibsLoader CloseLib succeeds when no handle was loaded.
 * @tc.type: FUNC
 */
HWTEST_F(NciNativeSelectorTest, CloseLibNoHandle001, TestSize.Level1)
{
    NciNativeSelector::NciLibsLoader loader;
    loader.handle_ = nullptr;
    loader.libPath_ = "missing";
    ASSERT_TRUE(loader.CloseLib());
}

/**
 * @tc.name: NewInstanceNoHandle001
 * @tc.desc: Test NciLibsLoader NewInstance returns null without a loaded handle.
 * @tc.type: FUNC
 */
HWTEST_F(NciNativeSelectorTest, NewInstanceNoHandle001, TestSize.Level1)
{
    NciNativeSelector::NciLibsLoader loader;
    loader.handle_ = nullptr;
    ASSERT_TRUE(loader.NewInstance() == nullptr);
}

/**
 * @tc.name: GetInterfacesWithNative001
 * @tc.desc: Test NciNativeSelector delegates to the loaded native interface.
 * @tc.type: FUNC
 */
HWTEST_F(NciNativeSelectorTest, GetInterfacesWithNative001, TestSize.Level1)
{
    NciNativeSelector &selector = NciNativeSelector::GetInstance();
    std::shared_ptr<INciNativeInterface> saved = selector.nativeInterface_;
    selector.nativeInterface_ = std::make_shared<NciNativeAdapterDefault>();
    ASSERT_TRUE(selector.GetNciCeInterface() != nullptr);
    ASSERT_TRUE(selector.GetNciNfccInterface() != nullptr);
    ASSERT_TRUE(selector.GetNciTagInterface() != nullptr);
    selector.nativeInterface_ = saved;
}

/**
 * @tc.name: GetInterfacesWithoutNative001
 * @tc.desc: Test NciNativeSelector returns null when no native interface is loaded.
 * @tc.type: FUNC
 */
HWTEST_F(NciNativeSelectorTest, GetInterfacesWithoutNative001, TestSize.Level1)
{
    NciNativeSelector &selector = NciNativeSelector::GetInstance();
    std::shared_ptr<INciNativeInterface> saved = selector.nativeInterface_;
    selector.nativeInterface_ = nullptr;
    ASSERT_TRUE(selector.GetNciCeInterface() == nullptr);
    ASSERT_TRUE(selector.GetNciNfccInterface() == nullptr);
    ASSERT_TRUE(selector.GetNciTagInterface() == nullptr);
    selector.nativeInterface_ = saved;
}

/**
 * @tc.name: LoadLibWithHandle001
 * @tc.desc: Test LoadLib returns false when handle already loaded.
 * @tc.type: FUNC
 */
HWTEST_F(NciNativeSelectorTest, LoadLibWithHandle001, TestSize.Level1)
{
    void *handle = dlopen("libc.so", RTLD_LAZY | RTLD_LOCAL);
    if (handle != nullptr) {
        NciNativeSelector::NciLibsLoader loader;
        loader.handle_ = handle;
        ASSERT_TRUE(!loader.LoadLib());
        loader.handle_ = nullptr;
        dlclose(handle);
    } else {
        NciNativeSelector::NciLibsLoader loader;
        loader.handle_ = reinterpret_cast<void *>(this);
        ASSERT_TRUE(!loader.LoadLib());
        loader.handle_ = nullptr;
    }
}

/**
 * @tc.name: NewInstanceMissingSymbol001
 * @tc.desc: Test NewInstance closes lib and returns null when symbols missing.
 * @tc.type: FUNC
 */
HWTEST_F(NciNativeSelectorTest, NewInstanceMissingSymbol001, TestSize.Level1)
{
    void *handle = dlopen("libc.so", RTLD_LAZY | RTLD_LOCAL);
    if (handle != nullptr) {
        NciNativeSelector::NciLibsLoader loader;
        loader.handle_ = handle;
        ASSERT_TRUE(loader.NewInstance() == nullptr);
    } else {
        NciNativeSelector::NciLibsLoader loader;
        loader.handle_ = nullptr;
        ASSERT_TRUE(loader.NewInstance() == nullptr);
    }
}
} // namespace TEST
} // namespace NFC
} // namespace OHOS
