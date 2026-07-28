/*
 * Copyright (c) 2015 Dan Wilcox <danomatika@gmail.com>
 *
 * BSD Simplified License.
 * For information on usage and redistribution, and for a DISCLAIMER OF ALL
 * WARRANTIES, see the file, "LICENSE.txt," in this distribution.
 *
 * See https://github.com/danomatika/ofxAppUtils for documentation
 *
 */
#include "ofxTransformPanel.h"

//--------------------------------------------------------------
ofxTransformPanel::ofxTransformPanel()
: transformer(nullptr) {
}

//--------------------------------------------------------------
ofxTransformPanel::~ofxTransformPanel() {
	removeButtonListeners();
}

//--------------------------------------------------------------
void ofxTransformPanel::setup(ofxTransformer *transformer,
	                          const std::string &name,
	                          const std::string &xmlFile,
	                          const std::string &warpXmlFile) {

	removeButtonListeners();
	clearControls();

	this->transformer = transformer;
	settingsFile = xmlFile;
	warpSettingsFile = warpXmlFile;
	if(!this->transformer) {
		ofLogWarning("ofxTransformPanel") << "setup called with null transformer";
		return;
	}

	// A standalone ofxGuiElement has no document to lay it out, draw it or
	// dispatch input. Keep the group inside this private GUI document.
	panel = gui.addGroup(name);

	// setup values from transformer
	position = panel->add<ofxGuiPointSlider>("position",
	                                          this->transformer->getPosition(), // val
	                                          ofPoint(-this->transformer->getRenderWidth(), -this->transformer->getRenderHeight(), -200), // min
	                                          ofPoint(this->transformer->getRenderWidth(), this->transformer->getRenderHeight(), 1000)); // max
	translate = panel->add<ofxGuiToggle>("translate", this->transformer->getTranslate());
	mirrorX = panel->add<ofxGuiToggle>("mirrorX", this->transformer->getMirrorX());
	mirrorY = panel->add<ofxGuiToggle>("mirrorY", this->transformer->getMirrorY());
	centering = panel->add<ofxGuiToggle>("centering", this->transformer->getCentering());
	aspect = panel->add<ofxGuiToggle>("aspect", this->transformer->getAspect());
	warp = panel->add<ofxGuiToggle>("warp", this->transformer->getWarp());
	editWarp = panel->add<ofxGuiButton>("edit warp");
	saveWarp = panel->add<ofxGuiButton>("save transform");
	reset = panel->add<ofxGuiButton>("reset everything");

	// setup callbacks
	if(editWarp) {
		editWarp->addListener(this, &ofxTransformPanel::editWarpPressed);
	}
	if(saveWarp) {
		saveWarp->addListener(this, &ofxTransformPanel::saveWarpPressed);
	}
	if(reset) {
		reset->addListener(this, &ofxTransformPanel::resetPressed);
	}

	// load settings if they exist
	if(!settingsFile.empty() && ofFile::doesFileExist(ofToDataPath(settingsFile))) {
		loadSettings();
	}
	if(!warpSettingsFile.empty()) {
		this->transformer->loadWarpSettings(warpSettingsFile);
	}
	update();
}

//--------------------------------------------------------------
void ofxTransformPanel::update() {
	if(!transformer || !position || !translate || !mirrorX || !mirrorY || !centering || !aspect || !warp) {
		return;
	}
	const ofPoint pos = *position;
	transformer->setPosition(pos.x, pos.y, pos.z);
	transformer->setTranslate(*translate);
	transformer->setMirrorX(*mirrorX);
	transformer->setMirrorY(*mirrorY);
	transformer->setCentering(*centering);
	transformer->setAspect(*aspect);
	transformer->setWarp(*warp);
}

//--------------------------------------------------------------
void ofxTransformPanel::draw() {
	if(!transformer || !panel) {
		return;
	}
	// The owned DOM document draws after the app. This hook only coordinates
	// visibility with the transformer's full-screen warp editor.
	panel->setHidden(transformer->getEditWarp());
}

//--------------------------------------------------------------
void ofxTransformPanel::setHidden(bool hidden) {
	if(panel) {
		panel->setHidden(hidden);
	}
}

//--------------------------------------------------------------
void ofxTransformPanel::loadSettings(const std::string &xmlFile) {
	if(!xmlFile.empty()) {
		settingsFile = xmlFile;
	}
	if(panel && !settingsFile.empty()) {
		panel->loadFromFile(ofToDataPath(settingsFile));
	}
}

//--------------------------------------------------------------
void ofxTransformPanel::saveSettings(const std::string &xmlFile) {
	if(!xmlFile.empty()) {
		settingsFile = xmlFile;
	}
	if(panel && !settingsFile.empty()) {
		panel->saveToFile(ofToDataPath(settingsFile));
	}
}

//--------------------------------------------------------------
void ofxTransformPanel::editWarpPressed() {
	if(!transformer) {
		return;
	}
	transformer->setEditWarp(true);
}

//--------------------------------------------------------------
void ofxTransformPanel::saveWarpPressed() {
	if(!transformer) {
		return;
	}
	saveSettings();
	if(!warpSettingsFile.empty()) {
		transformer->saveWarpSettings(warpSettingsFile);
	} else {
		ofLogWarning("ofxTransformPanel")
			<< "warp settings path is empty; persistence is disabled";
	}
}

//--------------------------------------------------------------
void ofxTransformPanel::resetPressed() {
	if(position) *position = ofPoint(0, 0, 0);
	if(translate) *translate = false;
	if(mirrorX) *mirrorX = false;
	if(mirrorY) *mirrorY = false;
	if(centering) *centering = false;
	if(aspect) *aspect = false;
	if(warp) *warp = false;
}

//--------------------------------------------------------------
void ofxTransformPanel::clearControls() {
	position = nullptr;
	translate = nullptr;
	mirrorX = nullptr;
	mirrorY = nullptr;
	centering = nullptr;
	aspect = nullptr;
	warp = nullptr;
	editWarp = nullptr;
	saveWarp = nullptr;
	reset = nullptr;
	if(panel) {
		gui.getDocument()->clear();
		panel = nullptr;
	}
}

//--------------------------------------------------------------
void ofxTransformPanel::removeButtonListeners() {
	if(editWarp) {
		editWarp->removeListener(this, &ofxTransformPanel::editWarpPressed);
	}
	if(saveWarp) {
		saveWarp->removeListener(this, &ofxTransformPanel::saveWarpPressed);
	}
	if(reset) {
		reset->removeListener(this, &ofxTransformPanel::resetPressed);
	}
}
