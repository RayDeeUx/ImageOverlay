#pragma once

class ImageOverlaySprite final : public cocos2d::CCSprite {
protected:
	bool initWithFile(const char*) override;
public:
	static ImageOverlaySprite* create(const char*);
	void setItAllUp();
	void scheduledFunc(float);
};