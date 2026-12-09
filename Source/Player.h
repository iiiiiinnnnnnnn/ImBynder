#pragma once

#include "ImBynder/ImBynder.h"
#include <SimpleMath.h>

class Player
{
public:
	void Update(float elapsedTime)
	{
		time.get() += elapsedTime;
		if (time.get() > 1.0f)
		{
			isAlive.editable = !isAlive.editable;
			time.get() = 0.0f;
		}
	}

	using Vector3 = DirectX::SimpleMath::Vector3;
	using Quaternion = DirectX::SimpleMath::Quaternion;

	// TODO: 3. プレイヤーにbynder_ptrの変数を追加する
	// オリジナルの構造体の場合は少し面倒ですがスコープ外に関数を追加します

	struct Transform
	{
		Vector3 position;
		Quaternion rotation;
		Vector3 scale;

		DEFINE_JSON_SERIALIZATION(
			Transform, position, rotation, scale);
	};

	ImGui::bynder_ptr<Transform> transform = ImGui::make_bynder(this, "Player/Transform", 
		Transform{Vector3::Zero, Quaternion::Identity, Vector3::One});

	ImGui::bynder_ptr<int> health = ImGui::make_bynder(this, "Player/health", 100);
	ImGui::bynder_ptr<bool> isAlive = ImGui::make_bynder(this, "Player/isAlive(editability toggles every second)", true, false);
	ImGui::bynder_ptr<float> time = ImGui::make_bynder(this, "Player/time", 0.0f);
	ImGui::bynder_ptr<std::string> name = ImGui::make_bynder(this, "Player/Profile/name", "Kitty");
	ImGui::bynder_ptr<std::wstring> title = ImGui::make_bynder(this, "Player/Profile/job", L"Hero");
};

// カスタム関数
template<>
struct ImBynder::Draw::Custom<Player::Transform>
{
	static bool Draw(const char* name, Player::Transform& value)
	{
		bool changed = false;
		if (ImGui::TreeNode(name))
		{
			changed |= ImBynder::Draw::Draw("position", value.position);
			changed |= ImBynder::Draw::Draw("rotation", value.rotation);
			changed |= ImBynder::Draw::Draw("scale", value.scale);

			ImGui::TreePop();
		}
		return changed;
	}
};