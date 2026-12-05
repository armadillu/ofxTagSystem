#include "ofApp.h"
#include <ios>

namespace {

void printObjectIDs(const string & label, const vector<string> & objectIDs){
	ofLogNotice() << label << " (" << objectIDs.size() << ") "
				  << (objectIDs.empty() ? "(none)" : ofJoinString(objectIDs, ", "));
}

}

void ofApp::setup(){

	//lets make 100 objects, and assign some randomized tags for each of the categories.
	for(int i = 0; i < 100; i++){
		string objectID = "obj_" + ofToString(i);

		string color;
		switch((int)floor(ofRandom(0,7))){
			case 0: color = "red"; break;
			case 1: color = "green"; break;
			case 2: color = "blue"; break;
			case 3: color = "orange"; break;
			case 4: color = "white"; break;
			case 5: color = "yellow"; break;
			case 6: color = "purple"; break;
		}

		//add a new tag for our objectID, with a random color (tags are always <string>) for the
		//"COLORS" category
		tm.addTagForObjectInCategory(objectID, color, COLORS);

		string shape;
		switch((int)floor(ofRandom(0,7))){
			case 0: shape = "circle"; break;
			case 1: shape = "triangle"; break;
			case 2: shape = "rectangle"; break;
			case 3: shape = "square"; break;
			case 4: shape = "hexagon"; break;
			case 5: shape = "ellipse"; break;
			case 6: shape = "line"; break;
		}
		//add a new tag for our objectID, with a random shape (tags are always <string>) for the
		//"SHAPES" category
		tm.addTagForObjectInCategory(objectID, shape, SHAPES);

		ofLogNotice() << objectID << " is '" << color << "' and '" << shape << "'";
	}

	//List all objects that are tagged "red" in the "COLORS" category
	ofLogNotice() << "\n\n ## Red Objects ##";
	vector<string> redObjects = tm.getObjectsWithTag(Tag<TAG_CATEGORIES>("red", COLORS));
	for(int i = 0; i < redObjects.size(); i++){
		ofLogNotice() << "red: " << redObjects[i];
	}

	//List all objects that are tagged "hexagon" in the "SHAPES" category
	ofLogNotice() << "\n\n ## hexagon Objects ##";
	vector<string> hexagonObjects = tm.getObjectsWithTag(Tag<TAG_CATEGORIES>("hexagon", SHAPES));
	for(int i = 0; i < hexagonObjects.size(); i++){
		ofLogNotice() << "hexagon: " << hexagonObjects[i];
	}


	//make an ordered name list of our TAG_CATEGORIES enum, to prettify the stats print
	vector<string>orderedCategoryNames;
	orderedCategoryNames.push_back("COLORS");
	orderedCategoryNames.push_back("SHAPES");

	//print stats for all Tag Categories (supply their names, as enum type is not printable)
	tm.printStats(orderedCategoryNames);

	//print object list for all tags in eac Category (supply their names, as enum type is not printable)
	tm.printObjectsForTagLists(orderedCategoryNames, true);

	//print num objects per tag in all Tag Categories (supply their names, as enum type is not printable)
	tm.printObjectsForTagLists(orderedCategoryNames, false);

	ofLogNotice() << "Tag values";
	using ExampleTag = Tag<TAG_CATEGORIES>;
	const ExampleTag unset;
	const ExampleTag silver("silver", COLORS);
	const ExampleTag gold("gold", COLORS);
	const ExampleTag star("star", SHAPES);
	const ExampleTag oval("oval", SHAPES);

	ofLogNotice() << std::boolalpha
				  << "Default tag has an empty name and an invalid category = "
				  << (unset.tag.empty() && unset.category == INVALID_TAG_CATEGORY);
	ofLogNotice() << std::boolalpha
				  << "Tags with the same name and category compare equal = "
				  << (silver == ExampleTag("silver", COLORS));
	ofLogNotice() << std::boolalpha << "Silver and gold differ = " << (silver != gold);
	ofLogNotice() << std::boolalpha << "Gold sorts before silver = " << (gold < silver);

	ofLogNotice() << "Limited queries and removal";
	// Use a copy to keep the original manager's assignments intact.
	auto sample = tm;
	// These tag names are outside the randomized color and shape lists.
	sample.addTagForObject("badge", silver);
	sample.addTagForObject("badge", star);
	sample.addTagsForObject("marker", {silver, star});
	sample.addTagForObject("token", silver);

	// A positive limit caps the results. Pass true to shuffle before applying the limit.
	printObjectIDs("All silver objects", sample.getObjectsWithTag(silver));
	printObjectIDs("First two silver objects",
				   sample.getObjectsWithTagInTagCategory(silver.tag, silver.category, 2));
	printObjectIDs("Two shuffled silver objects", sample.getObjectsWithTag(silver, 2, true));
	printObjectIDs("Invalid category lookup", sample.getObjectsWithTag(unset));

	// Removing badge drops both its color and its shape.
	sample.removeObjects({"badge"});
	printObjectIDs("Silver objects after removal", sample.getObjectsWithTag(silver));
	printObjectIDs("Star objects after removal", sample.getObjectsWithTag(star));

	ofLogNotice() << "Direct TagStorage access";
	TagStorage<TAG_CATEGORIES> storage;
	storage.addTagForObject("badge", silver);
	storage.addTagsForObject("marker", {silver, star});
	storage.addTagsForObject("token", {gold, oval});
	storage.addTagForObject("marker", silver); // Duplicate assignment keeps the same count.

	printObjectIDs("Stored silver objects", storage.getObjectIDsTaggedWith(silver));
	ofLogNotice() << std::boolalpha << "Silver exists = " << storage.tagExists(silver);
	ofLogNotice() << "Silver appearances = " << storage.getNumTagAppereances(silver);
	ofLogNotice() << "Distinct tags = " << storage.getNumTags();
	ofLogNotice() << "Distinct object IDs = " << storage.getNumObjects();

	storage.printStats("Sample storage");
	storage.printObjectsForTagList("Sample storage");        // Counts per tag
	storage.printObjectsForTagList("Sample storage", false); // Include object IDs

	// The lookup returns a reference. Pass it directly to removal or copy the IDs
	// if you need them afterward.
	storage.removeObjects(storage.getObjectIDsTaggedWith(silver));
	ofLogNotice() << std::boolalpha << "Silver exists after removal = " << storage.tagExists(silver);
	ofLogNotice() << "Distinct object IDs after removal = " << storage.getNumObjects();
}
