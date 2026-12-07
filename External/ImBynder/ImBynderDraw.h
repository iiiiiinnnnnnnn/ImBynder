#pragma once

#include <string>
#include <vector>
#include <array>
#include <optional>
#include <utility>
#include <type_traits>
#include <Windows.h>

#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>
#include <SimpleMath.h>
#include <DirectXCollision.h>

namespace ImBynder::Draw
{
    using namespace DirectX;
    using namespace DirectX::SimpleMath;

    template<class T>
    struct IsSequence : std::false_type {};

    template<class T, class Allocator>
    struct IsSequence<std::vector<T, Allocator>> : std::true_type {};

    template<class T, std::size_t N>
    struct IsSequence<std::array<T, N>> : std::true_type {};

    template<class T>
    struct IsOptional : std::false_type {};

    template<class T>
    struct IsOptional<std::optional<T>> : std::true_type {};

    // óÒãìå^ÇÃëIëéàÇì¡éÍâªÇ…ÇÊÇ¡ÇƒíËã`Ç∑ÇÈ
    template<class T>
    struct EnumItems
    {
        inline static constexpr std::array<
            std::pair<T, const char*>, 0> values{};
    };

    // ì∆é©ÉNÉâÉXÇÃï`âÊèàóùÇí«â¡Ç∑ÇÈÇΩÇﬂÇÃägí£êÊ
    template<class T>
    struct Custom
    {
        static void Draw(const char* name, T& value)
        {
            ImGui::Text("%s (Unsupported type)", name);
        }
    };

    template<class T>
    void Draw(const char* name, T& value);

    // ImGuiÇ™óvãÅÇ∑ÇÈêÆêîå^Ç÷ïœä∑ÇµÇƒÇ©ÇÁï“èWÇ∑ÇÈ
    template<class ImType, class T>
    void DrawIntegerAs(
        const char* name,
        ImGuiDataType type,
        T& value)
    {
        ImType temp = static_cast<ImType>(value);

        if (ImGui::DragScalar(name, type, &temp, 1.0f))
        {
            value = static_cast<T>(temp);
        }
    }

    template<class T>
    void DrawInteger(const char* name, T& value)
    {
        if constexpr (std::is_signed_v<T>)
        {
            if constexpr (sizeof(T) == 1)
            {
                DrawIntegerAs<ImS8>(
                    name, ImGuiDataType_S8, value);
            }
            else if constexpr (sizeof(T) == 2)
            {
                DrawIntegerAs<ImS16>(
                    name, ImGuiDataType_S16, value);
            }
            else if constexpr (sizeof(T) == 4)
            {
                DrawIntegerAs<ImS32>(
                    name, ImGuiDataType_S32, value);
            }
            else if constexpr (sizeof(T) == 8)
            {
                DrawIntegerAs<ImS64>(
                    name, ImGuiDataType_S64, value);
            }
        }
        else
        {
            if constexpr (sizeof(T) == 1)
            {
                DrawIntegerAs<ImU8>(
                    name, ImGuiDataType_U8, value);
            }
            else if constexpr (sizeof(T) == 2)
            {
                DrawIntegerAs<ImU16>(
                    name, ImGuiDataType_U16, value);
            }
            else if constexpr (sizeof(T) == 4)
            {
                DrawIntegerAs<ImU32>(
                    name, ImGuiDataType_U32, value);
            }
            else if constexpr (sizeof(T) == 8)
            {
                DrawIntegerAs<ImU64>(
                    name, ImGuiDataType_U64, value);
            }
        }
    }

    inline void DrawVector2(
        const char* name,
        float& x,
        float& y)
    {
        float values[2] = { x, y };

        if (ImGui::DragFloat2(name, values, 0.1f))
        {
            x = values[0];
            y = values[1];
        }
    }

    inline void DrawVector3(
        const char* name,
        float& x,
        float& y,
        float& z)
    {
        float values[3] = { x, y, z };

        if (ImGui::DragFloat3(name, values, 0.1f))
        {
            x = values[0];
            y = values[1];
            z = values[2];
        }
    }

    inline void DrawVector4(
        const char* name,
        float& x,
        float& y,
        float& z,
        float& w)
    {
        float values[4] = { x, y, z, w };

        if (ImGui::DragFloat4(name, values, 0.1f))
        {
            x = values[0];
            y = values[1];
            z = values[2];
            w = values[3];
        }
    }

    inline void DrawColor(const char* name, Color& value)
    {
        float color[4] =
        {
            value.x,
            value.y,
            value.z,
            value.w
        };

        if (ImGui::ColorEdit4(name, color))
        {
            value.x = color[0];
            value.y = color[1];
            value.z = color[2];
            value.w = color[3];
        }
    }

    // ImGuiÇÕUTF-8ÇégópÇ∑ÇÈÇΩÇﬂwstringÇïœä∑Ç∑ÇÈ
    inline std::string ToUtf8(const std::wstring& value)
    {
        int size = WideCharToMultiByte(
            CP_UTF8, 0, value.c_str(), -1,
            nullptr, 0, nullptr, nullptr);

        if (size == 0)
        {
            return {};
        }

        std::string result(size, '\0');

        WideCharToMultiByte(
            CP_UTF8, 0, value.c_str(), -1,
            result.data(), size, nullptr, nullptr);

        result.pop_back();

        return result;
    }

    inline void DrawWString(
        const char* name,
        std::wstring& value)
    {
        std::string text = ToUtf8(value);

        if (ImGui::InputText(name, &text))
        {
            int size = MultiByteToWideChar(
                CP_UTF8, MB_ERR_INVALID_CHARS,
                text.c_str(), -1, nullptr, 0);

            if (size == 0)
            {
                return;
            }

            std::wstring result(size, L'\0');

            MultiByteToWideChar(
                CP_UTF8, MB_ERR_INVALID_CHARS,
                text.c_str(), -1, result.data(), size);

            result.pop_back();

            value = std::move(result);
        }
    }

    template<class T>
    void DrawEnum(const char* name, T& value)
    {
        const auto& items = EnumItems<T>::values;

        if (items.empty())
        {
            using Underlying = std::underlying_type_t<T>;

            std::string number = std::to_string(
                static_cast<Underlying>(value));

            ImGui::Text(
                "%s: %s", name, number.c_str());

            return;
        }

        const char* preview = "Unknown";

        for (const auto& item : items)
        {
            if (value == item.first)
            {
                preview = item.second;
                break;
            }
        }

        if (ImGui::BeginCombo(name, preview))
        {
            for (const auto& item : items)
            {
                bool selected = value == item.first;

                if (ImGui::Selectable(item.second, selected))
                {
                    value = item.first;
                }

                if (selected)
                {
                    ImGui::SetItemDefaultFocus();
                }
            }

            ImGui::EndCombo();
        }
    }

    // ìoò^Ç≥ÇÍÇΩå^Ç©ÇÁï`âÊï˚ñ@Çé©ìÆîªï Ç∑ÇÈ
    template<class T>
    void Draw(const char* name, T& value)
    {
        if constexpr (std::is_same_v<T, bool>)
        {
            ImGui::Checkbox(name, &value);
        }
        else if constexpr (std::is_integral_v<T>)
        {
            DrawInteger(name, value);
        }
        else if constexpr (std::is_same_v<T, float>)
        {
            ImGui::DragFloat(name, &value, 0.1f);
        }
        else if constexpr (std::is_floating_point_v<T>)
        {
            double temp = static_cast<double>(value);

            if (ImGui::DragScalar(
                name, ImGuiDataType_Double, &temp, 0.1f))
            {
                value = static_cast<T>(temp);
            }
        }
        else if constexpr (std::is_same_v<T, std::string>)
        {
            ImGui::InputText(name, &value);
        }
        else if constexpr (std::is_same_v<T, std::wstring>)
        {
            DrawWString(name, value);
        }
        else if constexpr (std::is_same_v<T, Color>)
        {
            DrawColor(name, value);
        }
        else if constexpr (
            std::is_base_of_v<XMFLOAT2, T> ||
            std::is_same_v<T, ImVec2>)
        {
            DrawVector2(name, value.x, value.y);
        }
        else if constexpr (std::is_base_of_v<XMFLOAT3, T>)
        {
            DrawVector3(name, value.x, value.y, value.z);
        }
        else if constexpr (
            std::is_base_of_v<XMFLOAT4, T> ||
            std::is_same_v<T, ImVec4>)
        {
            DrawVector4(
                name,
                value.x,
                value.y,
                value.z,
                value.w);
        }
        else if constexpr (std::is_base_of_v<XMFLOAT4X4, T>)
        {
            if (ImGui::TreeNode(name))
            {
                for (int row = 0; row < 4; ++row)
                {
                    std::string label =
                        "Row " + std::to_string(row);

                    ImGui::DragFloat4(
                        label.c_str(),
                        value.m[row],
                        0.01f);
                }

                ImGui::TreePop();
            }
        }
        else if constexpr (std::is_same_v<T, Ray>)
        {
            if (ImGui::TreeNode(name))
            {
                Draw("Position", value.position);
                Draw("Direction", value.direction);

                ImGui::TreePop();
            }
        }
        else if constexpr (std::is_same_v<T, Viewport>)
        {
            if (ImGui::TreeNode(name))
            {
                Draw("X", value.x);
                Draw("Y", value.y);
                Draw("Width", value.width);
                Draw("Height", value.height);
                Draw("MinDepth", value.minDepth);
                Draw("MaxDepth", value.maxDepth);

                ImGui::TreePop();
            }
        }
        else if constexpr (std::is_same_v<T, BoundingBox>)
        {
            if (ImGui::TreeNode(name))
            {
                Draw("Center", value.Center);
                Draw("Extents", value.Extents);

                ImGui::TreePop();
            }
        }
        else if constexpr (std::is_same_v<T, BoundingSphere>)
        {
            if (ImGui::TreeNode(name))
            {
                Draw("Center", value.Center);
                Draw("Radius", value.Radius);

                ImGui::TreePop();
            }
        }
        else if constexpr (
            std::is_same_v<T, BoundingOrientedBox>)
        {
            if (ImGui::TreeNode(name))
            {
                Draw("Center", value.Center);
                Draw("Extents", value.Extents);
                Draw("Orientation", value.Orientation);

                ImGui::TreePop();
            }
        }
        else if constexpr (
            std::is_same_v<T, BoundingFrustum>)
        {
            if (ImGui::TreeNode(name))
            {
                Draw("Origin", value.Origin);
                Draw("Orientation", value.Orientation);

                Draw("RightSlope", value.RightSlope);
                Draw("LeftSlope", value.LeftSlope);
                Draw("TopSlope", value.TopSlope);
                Draw("BottomSlope", value.BottomSlope);

                Draw("Near", value.Near);
                Draw("Far", value.Far);

                ImGui::TreePop();
            }
        }
        else if constexpr (std::is_enum_v<T>)
        {
            DrawEnum(name, value);
        }
        else if constexpr (IsSequence<T>::value)
        {
            if (ImGui::TreeNode(name))
            {
                ImGui::Text("Size: %zu", value.size());

                for (std::size_t i = 0; i < value.size(); ++i)
                {
                    std::string label =
                        "[" + std::to_string(i) + "]";

                    // vector<bool>ÇÕí èÌÇÃbooléQè∆Çï‘Ç≥Ç»Ç¢
                    if constexpr (
                        std::is_same_v<typename T::value_type, bool>)
                    {
                        bool temp = value[i];

                        if (ImGui::Checkbox(label.c_str(), &temp))
                        {
                            value[i] = temp;
                        }
                    }
                    else
                    {
                        Draw(label.c_str(), value[i]);
                    }
                }

                ImGui::TreePop();
            }
        }
        else if constexpr (IsOptional<T>::value)
        {
            if (ImGui::TreeNode(name))
            {
                using ValueType = typename T::value_type;

                if constexpr (
                    std::is_default_constructible_v<ValueType>)
                {
                    bool enabled = value.has_value();

                    if (ImGui::Checkbox("Enabled", &enabled))
                    {
                        if (enabled)
                        {
                            value.emplace();
                        }
                        else
                        {
                            value.reset();
                        }
                    }
                }

                if (value.has_value())
                {
                    Draw("Value", value.value());
                }

                ImGui::TreePop();
            }
        }
        else
        {
            Custom<T>::Draw(name, value);
        }
    }
}