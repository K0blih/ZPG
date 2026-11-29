#include "Light.h"
#include "ILightObserver.h"

#include <algorithm>
#include <stdexcept>

Light::Light(int index, LightType type) : index(index)
{
	data.type = type;
}

void Light::subscribe(ILightObserver& observer)
{
	const auto it = std::find(observers.begin(), observers.end(), &observer);

	if (it == observers.end()) {
		observers.push_back(&observer);
	}

	observer.onLightChanged(index, data);
}

void Light::unsubscribe(ILightObserver& observer)
{
	std::erase(observers, &observer);
}

void Light::setPosition(const glm::vec3& value)
{
	if (data.position == value) {
		return;
	}
	data.position = value;
	notify();
}

void Light::setColor(const glm::vec3& value)
{
	data.color = value;
	notify();
}

void Light::setAttenuation(float constant, float linear, float quadratic)
{
	if (constant <= 0.0f || linear < 0.0f || quadratic < 0.0f) {
		throw std::invalid_argument("Attenuation requires constant > 0, linear >= 0, quadratic >= 0");
	}

	data.attenuation = glm::vec3(constant, linear, quadratic);
	notify();
}

void Light::setDirection(const glm::vec3& value)
{
	if (data.direction == value) {
		return;
	}
	data.direction = value;
	notify();
}

void Light::toggle()
{
	data.enabled = !data.enabled;
	notify();
}

void Light::notify()
{
	for (ILightObserver* observer : observers) {
		observer->onLightChanged(index, data);
	}
}
