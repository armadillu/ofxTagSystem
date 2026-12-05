//
//  TagManager.h
//  BaseApp
//
//  Created by Oriol Ferrer Mesià on 01/07/14.
//
//

#ifndef __BaseApp__CMSTagManager__
#define __BaseApp__CMSTagManager__

#include "ofMain.h"
#include "TagStorage.h"
#include <algorithm>
#include <random>


template <class C> //C : TagCategory
class TagManager{

public:

	TagManager(int numCategories){
		for(int i = 0; i < numCategories; ++i){
			tagSystems.emplace(static_cast<C>(i), TagStorage<C>{});
		}
	}

	vector<string> getObjectsWithTagInTagCategory(const string & tag,
												  C category,
												  int limitTo = 0){
		return getObjectsWithTag(Tag<C>(tag, category), limitTo);
	}


	vector<string> getObjectsWithTag(const Tag<C> & tag,
									 int limitTo = 0,
									 bool shuffled = false){

		const auto storage = tagSystems.find(tag.category);
		if(storage == tagSystems.end()){
			return {};
		}
		const auto & objects = storage->second.getObjectIDsTaggedWith(tag);
		const auto resultCount = limitTo > 0
			? std::min(static_cast<vector<string>::size_type>(limitTo), objects.size())
			: objects.size();
		if(shuffled && objects.size() > 1){
			static thread_local std::mt19937 rng{std::random_device{}()};
			auto result = objects;
			std::shuffle(result.begin(), result.end(), rng);
			result.resize(resultCount);
			return result;
		}
		return vector<string>(objects.begin(), objects.begin() + resultCount);
	}


	void addTagForObjectInCategory(const string & objectID, const string & tag, C category){
		addTagForObject(objectID, Tag<C>(tag, category));
	}

	void addTagsForObject(const string & objectID, const vector<Tag<C>> & tags){
		for(const auto & tag : tags){
			storeTagForObject(objectID, tag);
		}
	}

	void addTagForObject(const string & objectID, const Tag<C> & tag){
		if(!tag.tag.empty()){
			storeTagForObject(objectID, tag);
		}
	}

	void printStats(vector<string> orderedCategoryNames){
		vector<string>::size_type c = 0;
		for(auto & entry : tagSystems){
			const string catName = c < orderedCategoryNames.size() ? orderedCategoryNames[c] : string{};
			entry.second.printStats(catName);
			++c;
		}
	}

	void printObjectsForTagLists(vector<string> orderedCategoryNames, bool fullObjectList = false){
		vector<string>::size_type c = 0;
		for(auto & entry : tagSystems){
			const string catName = c < orderedCategoryNames.size() ? orderedCategoryNames[c] : string{};
			entry.second.printObjectsForTagList(catName, !fullObjectList);
			++c;
		}
	}

	void removeObjects(const vector<string> & objectIDsToRemove){

		for(auto & entry : tagSystems){
			entry.second.removeObjects(objectIDsToRemove);
		}
	}

private:

	void storeTagForObject(const string & objectID, const Tag<C> & tag){
		const auto storage = tagSystems.find(tag.category);
		if(storage != tagSystems.end()){
			storage->second.addTagForObject(objectID, tag);
		}
	}

	map<C, TagStorage<C>> tagSystems;
};

#endif /* defined(__BaseApp__CMSTagManager__) */
