#include <prevter.imageplus/include/api.hpp>
#include "ImageOverlaySprite.hpp"
#include "Manager.hpp"
#include "Utils.hpp"

using namespace geode::prelude;

ImageOverlaySprite* ImageOverlaySprite::create(const char* imageFile) {
	auto* ret = new ImageOverlaySprite();
	if (ret && ret->initWithFile(imageFile)) {
		ret->autorelease();
		return ret;
	}
	CC_SAFE_DELETE(ret);
	return nullptr;
}

bool ImageOverlaySprite::initWithFile(const char* content) {
	if (!CCSprite::initWithFile(content)) return false;
	return true;
}

void ImageOverlaySprite::setItAllUp() {
	Manager* manager = Manager::get();

	this->setPositionX((CCDirector::get()->getWinSize().width * manager->imagePositionX) / 100.f);
	this->setPositionY((CCDirector::get()->getWinSize().height * manager->imagePositionY) / 100.f);
	this->setAnchorPoint({manager->imageAnchorPointX, manager->imageAnchorPointY});
	this->setRotationX(manager->imageRotationX);
	this->setRotationY(manager->imageRotationY);
	this->setOpacity(manager->imageOpacity);
	this->setScaleX(manager->imageScaleX);
	this->setScaleY(manager->imageScaleY);
	this->setColor(manager->imageTint);

	this->setID("image-overlay-sprite"_spr);
	this->setTag(20260810);
	this->schedule(schedule_selector(ImageOverlaySprite::scheduledFunc));

	if (!this->getParent() && geode::OverlayManager::get()) geode::OverlayManager::get()->addChild(this);

	manager->iosIsAnimated = imgp::AnimatedSprite::from(this)->isAnimated();
	if (!manager->iosIsAnimated) return;

	if (manager->animatedImageForceLoop) imgp::AnimatedSprite::from(this)->setForceLoop(std::make_optional<bool>(true));
	imgp::AnimatedSprite::from(this)->setPlaybackSpeed(manager->animatedImagePlaybackSpeed);
}

void ImageOverlaySprite::scheduledFunc(float dt) {
	Utils::handleIOS();
}