#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Camera
{
public:
	glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
	glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
	glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

	float yaw = -90.0f, pitch = 0.0f;
	float lastX = 400, lastY = 300;
	float firstMouse = true;

	float fov = glm::radians(45.0f);

	glm::mat4 view() const;

	void move_forward(float speed);
	void move_backward(float speed);
	void move_left(float speed);
	void move_right(float speed);

	void mouse_handle(double xpos, double ypos);
	void scroll_handle(double xoffset, double yoffset);
};

