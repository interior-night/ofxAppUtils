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
#pragma once

#include "ofxGuiExtended.h"
#include "ofxTransformer.h"

/// \class TransformPanel
/// \brief ofxGui panel for transform control
///
/// note: requires including ofxGui in your project
class ofxTransformPanel {

	public:

		ofxTransformPanel();
		~ofxTransformPanel();

		/// Set the transformer to control and explicit writable persistence
		/// paths. Empty paths disable persistence rather than falling back to
		/// the application's sealed data directory.
		void setup(ofxTransformer *transformer, const std::string &name="Transform",
		           const std::string &xmlFile="",
		           const std::string &warpXmlFile="");
	
		/// update the transformer with the current panel settings
		void update();
	
		/// draw the panel
		void draw();
		void setHidden(bool hidden);

		/// load and save the control panel settings
		void loadSettings(const std::string &xmlFile="");
		void saveSettings(const std::string &xmlFile="");
	
		/// button callbacks
		void editWarpPressed();
		void saveWarpPressed();
		void resetPressed();

	protected:

		void clearControls();
		void removeButtonListeners();

		ofxTransformer *transformer; //< current transformer to control
		ofxGui gui; //< owns the DOM document that renders and dispatches input
		ofxGuiGroup2* panel = nullptr; //< transform controls owned by gui
		std::string settingsFile;
		std::string warpSettingsFile;

		ofxGuiPointSlider* position = nullptr; //< 3d transform origin
		ofxGuiToggle* translate = nullptr;     //< translate the origin?
		ofxGuiToggle* mirrorX = nullptr;       //< mirror horizontally?
		ofxGuiToggle* mirrorY = nullptr;       //< mirror vertically?
		ofxGuiToggle* aspect = nullptr;        //< keep aspect ratio?
		ofxGuiToggle* centering = nullptr;     //< center in middle of the screen?
		ofxGuiToggle* warp = nullptr;          //< enable the quad warper?
		ofxGuiButton* editWarp = nullptr;      //< edit quad warper
		ofxGuiButton* saveWarp = nullptr;      //< save quad warper
		ofxGuiButton* reset = nullptr;         //< reset everything
};
