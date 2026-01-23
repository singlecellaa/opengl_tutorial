#include "Camera.h"

glm::mat4 Camera::view() const {
	return glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
}

void Camera::move_forward(float speed) {
	cameraPos += speed * cameraFront;
}

void Camera::move_backward(float speed) {
	cameraPos -= speed * cameraFront;
}

void Camera::move_left(float speed) {
	cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * speed;
}

void Camera::move_right(float speed) {
	cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * speed;
}

void Camera::mouse_handle(double xpos, double ypos) {
	if (firstMouse) {
		lastX = xpos;
		lastY = ypos;
		firstMouse = false;
	}

	float xoffset = xpos - lastX;
	float yoffset = lastY - ypos;
	lastX = xpos;
	lastY = ypos;

	float sensitivity = 0.1f;
	xoffset *= sensitivity;
	yoffset *= sensitivity;

	yaw += xoffset;
	pitch += yoffset;

	if (pitch > 89.0f)
		pitch = 89.0f;
	if (pitch < -89.0f)
		pitch = -89.0f;

	glm::vec3 direction;
	direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
	direction.y = sin(glm::radians(pitch));
	direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
	cameraFront = glm::normalize(direction);
}

void Camera::scroll_handle(double xoffset, double yoffset) {
	fov -= (float)yoffset;
	if (fov < 1.0f)
		fov = 1.0f;
	if (fov > 45.0f)
		fov = 45.0f;
}