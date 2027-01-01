#include <Geode/Geode.hpp>

using namespace geode::prelude;

#include <Geode/modify/EndLevelLayer.hpp>
class $modify(MyEndLevelLayer, EndLevelLayer) {
	struct Fields {
		cocos2d::CCPoint m_starPos;
		bool isPlatformer;
	};

	void playStarEffect(float duration) { // 0 with fast menu, 1.75 without (3 coins), 1.4 without (2 coins), 1.05 without (1 coin)
		auto playLayer = PlayLayer::get();
		if (!playLayer || !playLayer->m_endLayerStars) return;

		if (duration > 0) {
			duration = 0.7f;
		}

		auto winSize = CCDirector::sharedDirector()->getWinSize();
		int stars = playLayer->m_level->m_stars;
		m_fields->isPlatformer = playLayer->m_level->isPlatformer();
		m_fields->m_starPos = ccp(winSize.width / 2.0f + 120.0f, winSize.height / 2.0f - 10.0f);

		auto container = CCNode::create();
    	m_mainLayer->addChild(container, 10);

		const char* filename = "GJ_bigStar_001.png";
		if (m_fields->isPlatformer) {
			filename = "GJ_bigMoon_001.png";
		}

		auto icon = CCSprite::createWithSpriteFrameName(filename);
		container->addChild(icon);
		icon->setPosition(ccp(0.0f, 15.0f));

		auto label = CCLabelBMFont::create(CCString::createWithFormat("+%i", stars)->getCString(), "bigFont.fnt");
		container->addChild(label);
		label->setPosition(ccp(-2.0f, -16.0f));
    	label->setScale(0.7f);

		container->setPosition(m_fields->m_starPos);
		container->setScale(3.0f);

		container->runAction(CCSequence::create(CCDelayTime::create(duration), CCEaseBounceOut::create(CCScaleTo::create(0.3f, 1.0f)), nullptr));
		container->runAction(CCSequence::create(CCDelayTime::create(duration + 0.2f), CCCallFunc::create(this, callfunc_selector(EndLevelLayer::starEnterFinished)), nullptr));

		icon->setOpacity(0);
		label->setOpacity(0);
		icon->runAction(CCSequence::create(CCDelayTime::create(duration), CCFadeIn::create(0.3f), nullptr));
		label->runAction(CCSequence::create(CCDelayTime::create(duration), CCFadeIn::create(0.3f), nullptr));
	}

	void starEnterFinished() {
		auto particle = CCParticleSystemQuad::create("starEffect.plist", 0);
		particle->setAutoRemoveOnFinish(true);
		particle->setPosition(m_fields->m_starPos + ccp(0.0f, 8.0f));
		m_mainLayer->addChild(particle, 9);
		
		FMODAudioEngine::get()->playEffect("highscoreGet02.ogg", 1.0f, 0.0f, 1.0f);
		
		auto color = ccc3(255, 255, 0);
		if(m_fields->isPlatformer) {
			color = ccc3(0, 255, 255);
		}

		auto circleWave = CCCircleWave::create(10.0f, 90.0f, 0.4f, 0);
		circleWave->setPosition(m_fields->m_starPos + ccp(0.0f, 8.0f));
		circleWave->m_color = color;
		m_mainLayer->addChild(circleWave, 9);
	}

	void playCoinEffect(float duration) { // 0 with fast menu, 0.7 without
		auto playLayer = PlayLayer::get();
		if (!m_coinsToAnimate || !playLayer) return;

		if (duration > 0 && playLayer->m_endLayerStars) {
			duration = 1.2f;
		}
		else if (duration > 0 && !playLayer->m_endLayerStars) {
			duration = 0.8f;
		}
		else if (duration == 0 && playLayer->m_endLayerStars) {
			duration = 0.4f;
		}
		else if (duration == 0) {
			duration = 0.1f;
		}

		for (unsigned int i = 0; i < m_coinsToAnimate->count(); i++) {
			auto coin = static_cast<CCSprite*>(m_coinsToAnimate->objectAtIndex(i));
			m_mainLayer->addChild(coin, 10);
			coin->setScale(3.0f);
			coin->setOpacity(0);

			float delay = duration + (i * 0.4f);

			auto animation = CCSpawn::create(CCEaseBounceOut::create(CCScaleTo::create(0.4f, 1.0f)), CCFadeIn::create(0.1f), nullptr);

			coin->runAction(CCSequence::create(CCDelayTime::create(delay), animation, nullptr));
			coin->runAction(CCSequence::create(CCDelayTime::create(delay + 0.1f), CCCallFuncO::create(this, callfuncO_selector(EndLevelLayer::coinEnterFinishedO), coin), nullptr));
		}
	}

	void playCurrencyEffect(float duration) {}
	void playDiamondEffect(float duration) {}
	void playEndEffect() {}
};