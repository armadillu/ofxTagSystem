//
//  TagStorage.h
//  BaseApp
//
//  Created by Oriol Ferrer Mesià on 02/07/14.
//
//

#ifndef __BaseApp__TagStorage__
#define __BaseApp__TagStorage__

#include "ofMain.h"
#include "Tag.h"
#include <algorithm>
#include <unordered_set>

template <class C>
class TagStorage{

public:

	void addTagsForObject(string objectID, const vector<Tag<C>> & tagsList){
		for(const auto & tag : tagsList){
			addTagForObject(objectID, tag);
		}
	}

	void addTagForObject(const string & objectID, const Tag<C> & tag){
		const auto it = objectsByTag.find(tag);
		if(it == objectsByTag.end()){
			objectsByTag.emplace(tag, vector<string>{objectID});
		}else{
			auto & objects = it->second;
			if(std::find(objects.begin(), objects.end(), objectID) == objects.end()){
				objects.push_back(objectID);
			}
		}
	}

	// Removing a tag's last object invalidates the reference to its list.
	const vector<string>& getObjectIDsTaggedWith(Tag<C> tag){
		const auto it = objectsByTag.find(tag);
		return it != objectsByTag.end() ? it->second : emptyVector;
	}

	bool tagExists(Tag<C> tag){
		return objectsByTag.find(tag) != objectsByTag.end();
	}

	int getNumTagAppereances(Tag<C> tag){
		return static_cast<int>(getObjectIDsTaggedWith(tag).size());
	}

	int getNumTags(){
		return static_cast<int>(objectsByTag.size());
	}

	int getNumObjects(){
		std::unordered_set<string> uniqueIDs;
		for(const auto & entry : objectsByTag){
			uniqueIDs.insert(entry.second.begin(), entry.second.end());
		}
		return static_cast<int>(uniqueIDs.size());
	}

	void printStats(string name){
		ofLogNotice() << "++++ Stats for \"" << name << "\" Tags +++++++++++++++++++++++++++++++++++";
		ofLogNotice() << "+ num unique tags : " << getNumTags();
		if(objectsByTag.empty()){
			ofLogNotice() << "+ avg objects per tag is 0";
			return;
		}

		auto leastUsed = objectsByTag.begin();
		auto mostUsed = leastUsed;
		double total = 0;
		for(auto it = objectsByTag.begin(); it != objectsByTag.end(); ++it){
			const auto objectCount = it->second.size();
			if(objectCount < leastUsed->second.size()){
				leastUsed = it;
			}
			if(objectCount > mostUsed->second.size()){
				mostUsed = it;
			}
			total += objectCount;
		}
		ofLogNotice() << "+ tag least used is \"" << leastUsed->first.tag << "\" (" << leastUsed->second.size() << ")";
		ofLogNotice() << "+ tag most used is \"" << mostUsed->first.tag << "\" (" << mostUsed->second.size() << ")";
		ofLogNotice() << "+ avg objects per tag is " << total / objectsByTag.size();
	}

	void printObjectsForTagList(string name, bool onlyStats = true){

		if(onlyStats){
			ofLogNotice() << "== Object Counts for Tag \"" << name << "\" =================================";
		}else{
			ofLogNotice() << "== Objects for Tag List For \"" << name << "\" =================================";
		}
		for(const auto & entry : objectsByTag){
			const auto & tag = entry.first;
			const auto & objects = entry.second;
			if(onlyStats){
				ofLogNotice() << tag.tag << ": " << objects.size();
			}else{
				string t = "== ";
				for(vector<string>::size_type i = 0; i < objects.size(); ++i){
					t += objects[i];
					if(i + 1 < objects.size()) t += ", ";
				}
				ofLogNotice() << tag.tag << ": (" << objects.size() << ") " << t;
			}
		}
		ofLogNotice() << "=================================================";
	}

	void removeObjects(const vector<string> & objectIdsToRemove){
		if(objectIdsToRemove.empty()){
			return;
		}
		// The input may refer to a tag's own object list.
		const std::unordered_set<string> ids(objectIdsToRemove.begin(), objectIdsToRemove.end());
		for(auto it = objectsByTag.begin(); it != objectsByTag.end();){
			auto & objects = it->second;
			const auto removed = std::remove_if(objects.begin(), objects.end(), [&ids](const string & id){
				return ids.find(id) != ids.end();
			});
			objects.erase(removed, objects.end());
			if(objects.empty()){
				it = objectsByTag.erase(it);
			}else{
				++it;
			}
		}
	}

private:

	map<Tag<C>, vector<string>> objectsByTag;
	vector<string> emptyVector;
};

#endif
