#pragma once

namespace SeedCore
{
	class SEEDCORE_API EditorCamera
	{
	public:
		void Tick(Float elapsedTime);

		void Resize(Float width, Float height);

		void Eye(Vector3 eye);

		void Focus(Vector3 focus);

		void FocusOn(Vector3 targetPosition, Float radius = 0.0f);

		void Up(Vector3 up);

		void Near(Float nearPlane);

		void Far(Float farPlane);

		void Fov(Float fieldOfView);

		Vector3 Eye()const;

		Vector3 Focus()const;

		Vector3 Up()const;

		Vector3 Forward()const;

		Vector3 Right()const;

		Float Near()const;

		Float Far()const;

		Float Fov()const;

		Float AspectRatio()const;

		Float Width()const;

		Float Height()const;

		Matrix View()const;

		Matrix InverseView()const;

		Matrix Projection()const;

		Matrix InverseProjection()const;

		Matrix NonJitterProjection()const;

		Matrix CurrentViewProjection()const;

		Matrix PreviousViewProjection()const;

		Matrix PreviousNonJitterViewProjection()const;

		Matrix InverseViewProjection()const;

		Matrix NonJitterViewProjection()const;

	private:
		Vector3 eye_ = Vector3(0.0f, 0.0f, -10.0f);

		Vector3 focus_ = Vector3::Zero;

		Vector3 up_ = Vector3::Up;

		Vector3 forward_ = Vector3::Forward;

		Vector3 right_ = Vector3::Right;

		Bool focusing_ = false;
		Vector3 focusStartEye_ = Vector3::Zero;
		Vector3 focusStartFocus_ = Vector3::Zero;
		Vector3 focusTargetEye_ = Vector3::Zero;
		Vector3 focusTargetFocus_ = Vector3::Zero;
		Float focusElapsed_ = 0.0f;
		Float focusDuration_ = 0.35f;

		Float nearPlane_ = 0.001f;

		Float farPlane_ = 1000.0f;

		Float fieldOfView_ = 60.0f;

		Float aspectRatio_ = 16.0f / 9.0f;

		Vector2 jitter_ = Vector2(0.5f, 0.5f);

		Uint32 frameIndex_ = 0;

		Matrix view_ = Matrix::Identity;

		Matrix inverseView_ = Matrix::Identity;

		Matrix projection_ = Matrix::Identity;

		Matrix inverseProjection_ = Matrix::Identity;

		Matrix nonJitterProjection_ = Matrix::Identity;

		Matrix currentViewProjection_ = Matrix::Identity;

		Matrix previousViewProjection_ = Matrix::Identity;

		Matrix previousNonJitterViewProjection_ = Matrix::Identity;

		Matrix inverseViewProjection_ = Matrix::Identity;

		Matrix nonJitterViewProjection_ = Matrix::Identity;

		Float width_ = 1280.0f;

		Float height_ = 720.0f;
	};
}