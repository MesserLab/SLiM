//
//  eidos_class_Object.cpp
//  Eidos
//
//  Created by Ben Haller on 10/12/20.
//  Copyright (c) 2020-2026 Benjamin C. Haller.  All rights reserved.
//	A product of the Messer Lab, http://messerlab.org/slim/
//

//	This file is part of Eidos.
//
//	Eidos is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by
//	the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
//
//	Eidos is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
//	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for more details.
//
//	You should have received a copy of the GNU General Public License along with Eidos.  If not, see <http://www.gnu.org/licenses/>.


#include "eidos_class_Object.h"

#include <string>
#include <algorithm>
#include <vector>

#include "eidos_interpreter.h"
#include "eidos_value.h"
#include "eidos_class_Object.h"
#include "eidos_class_Dictionary.h"
#include "eidos_class_DataFrame.h"
#include "eidos_class_Image.h"
#include "eidos_class_Palette.h"
#include "eidos_class_TestElement.h"
#include "json.hpp"


//
//	EidosObject
//
#pragma mark -
#pragma mark EidosObject
#pragma mark -

// EidosObject::Class() is not defined, to make this an abstract base class; but of course its class is gEidosObject_Class
/*const EidosClass *EidosObject::Class(void) const
{
	return gEidosObject_Class;
}*/

const EidosClass *EidosObject::Superclass(void) const
{
	const EidosClass *class_object = Class();
	const EidosClass *superclass_object = class_object ? class_object->Superclass() : nullptr;
	
	return superclass_object;
}

bool EidosObject::IsKindOfClass(const EidosClass *p_class_object) const
{
	const EidosClass *class_object = Class();
	
	do
	{
		if (class_object == p_class_object)
			return true;
		
		class_object = class_object->Superclass();
	}
	while (class_object);
	
	return false;
}

bool EidosObject::IsMemberOfClass(const EidosClass *p_class_object) const
{
	return (Class() == p_class_object);
}

void EidosObject::Print(std::ostream &p_ostream) const
{
	p_ostream << Class()->ClassNameForDisplay();
}

nlohmann::json EidosObject::JSONRepresentation(void) const
{
	// undefined, raises; subclass that know how to serialize themselves can override
	EIDOS_TERMINATION << "ERROR (EidosObject::JSONRepresentation): objects, apart from Dictionary objects, cannot be converted to JSON." << EidosTerminate(nullptr);
}

EidosValue_SP EidosObject::GetProperty(EidosGlobalStringID p_property_id)
{
	// This is the backstop, called by subclasses
	EIDOS_TERMINATION << "ERROR (EidosObject::GetProperty): property " << EidosStringRegistry::StringForGlobalStringID(p_property_id) << " is not defined for object element type " << Class()->ClassNameForDisplay() << "." << EidosTerminate(nullptr);
}

void EidosObject::SetProperty(EidosGlobalStringID p_property_id, const EidosValue &p_value)
{
#pragma unused(p_value)
	// This is the backstop, called by subclasses
	const EidosPropertySignature *signature = Class()->SignatureForProperty(p_property_id);
	
	if (!signature)
		EIDOS_TERMINATION << "ERROR (EidosObject::SetProperty): property " << EidosStringRegistry::StringForGlobalStringID(p_property_id) << " is not defined for object element type " << Class()->ClassNameForDisplay() << "." << EidosTerminate(nullptr);
	
	bool readonly = signature->read_only_;
	
	// Check whether setting a read-only property was attempted; we can do this on behalf of all our subclasses
	if (readonly)
		EIDOS_TERMINATION << "ERROR (EidosObject::SetProperty for " << Class()->ClassNameForDisplay() << "): attempt to set a new value for read-only property " << EidosStringRegistry::StringForGlobalStringID(p_property_id) << "." << EidosTerminate(nullptr);
	else
		EIDOS_TERMINATION << "ERROR (EidosObject::SetProperty for " << Class()->ClassNameForDisplay() << "): (internal error) setting a new value for read-write property " << EidosStringRegistry::StringForGlobalStringID(p_property_id) << " was not handled by subclass." << EidosTerminate(nullptr);
}

EidosValue_SP EidosObject::ExecuteInstanceMethod(EidosGlobalStringID p_method_id, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter)
{
#pragma unused(p_arguments, p_interpreter)
	switch (p_method_id)
	{
		case gEidosID_str:					return ExecuteMethod_str(p_method_id, p_arguments, p_interpreter);
		case gEidosID_stringRepresentation:	return ExecuteMethod_stringRepresentation(p_method_id, p_arguments, p_interpreter);
			
		default:
		{
			// Check whether the method call failed due to a bad subclass implementation
			const std::vector<EidosMethodSignature_CSP> *methods = Class()->Methods();
			const std::string &method_name = EidosStringRegistry::StringForGlobalStringID(p_method_id);
			
			for (const EidosMethodSignature_CSP &method_sig : *methods)
				if (method_sig->call_name_.compare(method_name) == 0)
					EIDOS_TERMINATION << "ERROR (EidosObject::ExecuteInstanceMethod for " << Class()->ClassNameForDisplay() << "): (internal error) method " << method_name << " was not handled by subclass." << EidosTerminate(nullptr);
			
			// Otherwise, we have an unrecognized method, so throw
			EIDOS_TERMINATION << "ERROR (EidosObject::ExecuteInstanceMethod for " << Class()->ClassNameForDisplay() << "): unrecognized method name " << method_name << "." << EidosTerminate(nullptr);
		}
	}
}

//	*********************	– (void)str(void)
//
EidosValue_SP EidosObject::ExecuteMethod_str(EidosGlobalStringID p_method_id, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter)
{
#pragma unused (p_method_id, p_arguments, p_interpreter)
	
	// before writing anything, erase a progress line if we've got one up, to try to make a clean slate
	Eidos_EraseProgress();
	
	std::ostream &output_stream = p_interpreter.ExecutionOutputStream();
	
	output_stream << Class()->ClassNameForDisplay() << ":" << std::endl;
	
	const std::vector<EidosPropertySignature_CSP> *properties = Class()->Properties();
	
	for (const EidosPropertySignature_CSP &property_sig : *properties)
	{
		const std::string &property_name = property_sig->property_name_;
		
		if (property_name.substr(0, 1).compare("_") == 0)
			continue;	// skip internal properties that start with an underscore
		
		EidosGlobalStringID property_id = property_sig->property_id_;
		EidosValue_SP property_value;
		bool oldSuppressWarnings = gEidosSuppressWarnings;
		
		gEidosSuppressWarnings = true;		// prevent warnings from questionable property accesses from producing warnings in the user's output pane
		
		try {
			property_value = GetProperty(property_id);
		} catch (...) {
			// throw away the raise message
			gEidosTermination.clear();
			gEidosTermination.str(gEidosStr_empty_string);
		}
		
		gEidosSuppressWarnings = oldSuppressWarnings;
		
		if (property_value)
		{
			EidosValueType property_type = property_value->Type();
			int property_count = property_value->Count();
			int property_dimcount = property_value->DimensionCount();
			const int64_t *property_dims = property_value->Dimensions();
			
			output_stream << "\t" << property_name << " " << property_sig->PropertySymbol() << " ";
			
			if (property_count == 0)
			{
				// zero-length vectors get printed according to the standard code in EidosValue
				property_value->Print(output_stream);
			}
			else
			{
				// start with the type, and then the class for object-type values
				output_stream << property_type;
				
				if (property_type == EidosValueType::kValueObject)
					output_stream << "<" << property_value->ElementType() << ">";
				
				// then print the ranges for each dimension
				output_stream << " [";
				
				if (property_dimcount == 1)
					output_stream << "0:" << (property_count - 1) << "] ";
				else
				{
					for (int dim_index = 0; dim_index < property_dimcount; ++dim_index)
					{
						if (dim_index > 0)
							output_stream << ", ";
						output_stream << "0:" << (property_dims[dim_index] - 1);
					}
					
					output_stream << "] ";
				}
				
				// finally, print up to two values, if available, followed by an ellipsis if not all values were printed
				int output_count = std::min(2, property_count);
				
				for (int output_index = 0; output_index < output_count; ++output_index)
				{
					EidosValue_SP value = property_value->GetValueAtIndex(output_index, nullptr);
					
					if (output_index > 0)
						output_stream << gEidosStr_space_string;
					
					output_stream << *value;
				}
				
				if (property_count > output_count)
					output_stream << " ...";
			}
			
			output_stream << std::endl;
		}
		else
		{
			// The property threw an error when we tried to access it, which is allowed
			// for properties that are only valid in specific circumstances
			output_stream << "\t" << property_name << " " << property_sig->PropertySymbol() << " <inaccessible>" << std::endl;
		}
	}
	
	return gStaticEidosValueVOID;
}

//	*********************	– (string$)stringRepresentation(void)
//
EidosValue_SP EidosObject::ExecuteMethod_stringRepresentation(EidosGlobalStringID p_method_id, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter)
{
#pragma unused (p_method_id, p_arguments, p_interpreter)
	
	std::ostringstream oss;
	
	Print(oss);
	
	return EidosValue_SP(new (gEidosValuePool->AllocateChunk()) EidosValue_String(oss.str()));
}

EidosValue_SP EidosObject::ContextDefinedFunctionDispatch(const std::string &p_function_name, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter)
{
#pragma unused(p_function_name, p_arguments, p_interpreter)
	EIDOS_TERMINATION << "ERROR (EidosObject::ContextDefinedFunctionDispatch for " << Class()->ClassNameForDisplay() << "): (internal error) unimplemented Context function dispatch." << EidosTerminate(nullptr);
}

std::ostream &operator<<(std::ostream &p_outstream, const EidosObject &p_element)
{
	p_element.Print(p_outstream);	// get dynamic dispatch
	
	return p_outstream;
}


//
//	EidosClass
//
#pragma mark -
#pragma mark EidosClass
#pragma mark -

// global class registry; this non-const accessor is private
std::vector<EidosClass *> &EidosClass::EidosClassRegistry(void)
{
	// Our global registry is handled this way, so that we don't run into order-of-initialization issues
	static std::vector<EidosClass *> *classRegistry = nullptr;
	
	if (!classRegistry)
	{
		THREAD_SAFETY_IN_ANY_PARALLEL("EidosClass::EidosClassRegistry(): not warmed up");
		
		classRegistry = new std::vector<EidosClass *>;
	}
	
	return *classRegistry;
}

std::vector<EidosClass *> EidosClass::RegisteredClasses(bool p_builtin, bool p_context)
{
	// EidosClass::EidosClassRegistry() contains every class that has an allocated EidosClass object; we want to filter that
	std::vector<EidosClass *> &classRegistry = EidosClass::EidosClassRegistry();
	
	if (classRegistry.size() == 0)
		std::cout << "EidosClass::RegisteredClasses() called before classes have been registered" << std::endl;
	
	std::vector<EidosClass *> filteredRegistry;
	
	for (EidosClass *class_object : classRegistry)
	{
		bool builtin = false;
		
		// It's unfortunate to have to hard-code this here, but I can't think of a better
		// heuristic that wouldn't hard-code some detail about SLiM here...
		if ((class_object == gEidosObject_Class) ||
			(class_object == gEidosTestElement_Class) ||
			(class_object == gEidosTestElementNRR_Class) ||
			(class_object == gEidosDictionaryUnretained_Class) ||
			(class_object == gEidosDictionaryRetained_Class) ||
			(class_object == gEidosDataFrame_Class) ||
			(class_object == gEidosImage_Class) ||
			(class_object == gEidosPalette_Class))
			builtin = true;
		
		if ((builtin && p_builtin) || (!builtin && p_context))
			filteredRegistry.emplace_back(class_object);
	}
	
	return filteredRegistry;
}

std::vector<EidosPropertySignature_CSP> EidosClass::RegisteredClassProperties(bool p_builtin, bool p_context)
{
	std::vector<EidosPropertySignature_CSP> propertySignatures;
	std::vector<EidosClass *> classRegistry = EidosClass::RegisteredClasses(p_builtin, p_context);
	
	for (const EidosClass *class_object : classRegistry)
	{
		const std::vector<EidosPropertySignature_CSP> *properties = class_object->Properties();
		
		propertySignatures.insert(propertySignatures.end(), properties->begin(), properties->end());
	}
	
	// sort by pointer; we want pointer-identical signatures to end up adjacent
	std::sort(propertySignatures.begin(), propertySignatures.end());
	
	// then unique by pointer value to get a list of unique signatures (which may not be unique by name)
	auto unique_end_iter = std::unique(propertySignatures.begin(), propertySignatures.end());
	propertySignatures.resize(std::distance(propertySignatures.begin(), unique_end_iter));
	
	// now sort by name
	std::sort(propertySignatures.begin(), propertySignatures.end(), CompareEidosPropertySignatures);
	
	return propertySignatures;
}

std::vector<EidosMethodSignature_CSP> EidosClass::RegisteredClassMethods(bool p_builtin, bool p_context)
{
	std::vector<EidosMethodSignature_CSP> methodSignatures;
	std::vector<EidosClass *> classRegistry = EidosClass::RegisteredClasses(p_builtin, p_context);
	
	for (const EidosClass *class_object : classRegistry)
	{
		const std::vector<EidosMethodSignature_CSP> *methods = class_object->Methods();
		
		methodSignatures.insert(methodSignatures.end(), methods->begin(), methods->end());
	}
	
	// sort by pointer; we want pointer-identical signatures to end up adjacent
	std::sort(methodSignatures.begin(), methodSignatures.end());
	
	// then unique by pointer value to get a list of unique signatures (which may not be unique by name)
	auto unique_end_iter = std::unique(methodSignatures.begin(), methodSignatures.end());
	methodSignatures.resize(std::distance(methodSignatures.begin(), unique_end_iter));
	
	// now sort by name
	std::sort(methodSignatures.begin(), methodSignatures.end(), CompareEidosCallSignatures);
	
	return methodSignatures;
}

void EidosClass::CheckForDuplicateMethodsOrProperties(void)
{
	std::vector<EidosPropertySignature_CSP> all_properties = RegisteredClassProperties(true, true);
	std::vector<EidosMethodSignature_CSP> all_methods = RegisteredClassMethods(true, true);
	
	// print out any property signatures that are identical by name but are not identical
	{
		EidosPropertySignature_CSP previous_sig = nullptr;
		
		for (const EidosPropertySignature_CSP &sig : all_properties)
		{
			if (previous_sig && (sig->property_name_.compare(previous_sig->property_name_) == 0))
			{
				// We have a name collision.  That is OK as long as the property signatures are identical.
				if ((sig->property_id_ != previous_sig->property_id_) ||
					(sig->read_only_ != previous_sig->read_only_) ||
					(sig->value_mask_ != previous_sig->value_mask_) ||
					(sig->value_class_ != previous_sig->value_class_))
					std::cout << "Duplicate property name with different signature: " << sig->property_name_ << std::endl;
			}
			
			previous_sig = sig;
		}
	}
	
	// print out any method signatures that are identical by name but are not identical
	{
		EidosMethodSignature_CSP previous_sig = nullptr;
		
		for (const EidosMethodSignature_CSP &sig : all_methods)
		{
			if (previous_sig && (sig->call_name_.compare(previous_sig->call_name_) == 0))
			{
				// We have a name collision.  That is OK as long as the method signatures are identical.
				const EidosMethodSignature *sig1 = sig.get();
				const EidosMethodSignature *sig2 = previous_sig.get();
				
				if ((typeid(*sig1) != typeid(*sig2)) ||
					(sig->is_class_method != previous_sig->is_class_method) ||
					(sig->call_name_ != previous_sig->call_name_) ||
					(sig->return_mask_ != previous_sig->return_mask_) ||
					(sig->return_class_ != previous_sig->return_class_) ||
					(sig->arg_masks_ != previous_sig->arg_masks_) ||
					(sig->arg_names_ != previous_sig->arg_names_) ||
					(sig->arg_classes_ != previous_sig->arg_classes_) ||
					(sig->has_optional_args_ != previous_sig->has_optional_args_) ||
					(sig->has_ellipsis_ != previous_sig->has_ellipsis_))
					std::cout << "Duplicate method name with a different signature: " << sig->call_name_ << std::endl;
			}
			
			previous_sig = sig;
		}
	}
}

// this constructor sets the display name to be the same as the class name
EidosClass::EidosClass(const std::string &p_class_name, EidosClass *p_superclass) : class_name_(p_class_name), class_name_for_display_(p_class_name), superclass_(p_superclass)
{
	THREAD_SAFETY_IN_ANY_PARALLEL("EidosClass::EidosClass(): not warmed up");
	
	// Every EidosClass instance gets added to a shared registry, so that Eidos can find them all
	EidosClassRegistry().emplace_back(this);
}

// this constructor takes a separate display name; DictionaryRetained uses this to set its display name to Dictionary
EidosClass::EidosClass(const std::string &p_class_name, const std::string &p_display_name, EidosClass *p_superclass) : class_name_(p_class_name), class_name_for_display_(p_display_name), superclass_(p_superclass)
{
	THREAD_SAFETY_IN_ANY_PARALLEL("EidosClass::EidosClass(): not warmed up");
	
	// Every EidosClass instance gets added to a shared registry, so that Eidos can find them all
	EidosClassRegistry().emplace_back(this);
}

EidosClass::~EidosClass(void)
{
}

bool EidosClass::UsesRetainRelease(void) const
{
	return false;
}

bool EidosClass::IsSubclassOfClass(const EidosClass *p_class_object) const
{
	const EidosClass *class_object = this;
	
	do
	{
		if (class_object == p_class_object)
			return true;
		
		class_object = class_object->Superclass();
	}
	while (class_object);
	
	return false;
}

void EidosClass::CacheDispatchTables(void)
{
	// This can be called more than once during startup, because Eidos warms up and then SLiM warms up
	if (dispatches_cached_)
		return;
	
	{
		const std::vector<EidosPropertySignature_CSP> *properties = Properties();
		int32_t last_id = -1;
		
		for (const EidosPropertySignature_CSP &sig : *properties)
			last_id = std::max(last_id, (int32_t)sig->property_id_);
		
		property_signatures_dispatch_capacity_ = last_id + 1;
		
		// this limit may need to be lifted someday, but for now it's a sanity check if the uniquing code changes
		// all properties should use explicitly registered strings, in the present design, so they should all be <= gEidosID_LastContextEntry
		if ((int64_t)property_signatures_dispatch_capacity_ > (int64_t)gEidosID_LastContextEntry)
			EIDOS_TERMINATION << "ERROR (EidosClass::CacheDispatchTables): (internal error) property dispatch table unreasonably large for class " << ClassName() << "." << EidosTerminate(nullptr);
		
		property_signatures_dispatch_ = (EidosPropertySignature_CSP *)calloc(property_signatures_dispatch_capacity_, sizeof(EidosPropertySignature_CSP));
		if (!property_signatures_dispatch_)
			EIDOS_TERMINATION << "ERROR (EidosClass::CacheDispatchTables): allocation failed; you may need to raise the memory limit for SLiM." << EidosTerminate(nullptr);
		
		for (const EidosPropertySignature_CSP &sig : *properties)
			property_signatures_dispatch_[sig->property_id_] = sig;
	}
	
	{
		const std::vector<EidosMethodSignature_CSP> *methods = Methods();
		int32_t last_id = -1;
		
		for (const EidosMethodSignature_CSP &sig : *methods)
			last_id = std::max(last_id, (int32_t)sig->call_id_);
		
		method_signatures_dispatch_capacity_ = last_id + 1;
		
		// this limit may need to be lifted someday, but for now it's a sanity check if the uniquing code changes
		if (method_signatures_dispatch_capacity_ > 640)
			EIDOS_TERMINATION << "ERROR (EidosClass::CacheDispatchTables): (internal error) method dispatch table unreasonably large for class " << ClassName() << "." << EidosTerminate(nullptr);
		
		method_signatures_dispatch_ = (EidosMethodSignature_CSP *)calloc(method_signatures_dispatch_capacity_, sizeof(EidosMethodSignature_CSP));
		if (!method_signatures_dispatch_)
			EIDOS_TERMINATION << "ERROR (EidosClass::CacheDispatchTables): allocation failed; you may need to raise the memory limit for SLiM." << EidosTerminate(nullptr);
		
		for (const EidosMethodSignature_CSP &sig : *methods)
			method_signatures_dispatch_[sig->call_id_] = sig;
	}
	
	//std::cout << ElementType() << " property/method lookup table capacities: " << property_signatures_dispatch_capacity_ << " / " << method_signatures_dispatch_capacity_ << " (" << ((property_signatures_dispatch_capacity_ + method_signatures_dispatch_capacity_) * sizeof(EidosPropertySignature *)) << " bytes)" << std::endl;
	
	dispatches_cached_ = true;
}

void EidosClass::RaiseForDispatchUninitialized(void) const
{
	EIDOS_TERMINATION << "ERROR (EidosClass::RaiseForDispatchUninitialized): (internal error) dispatch tables not initialized for class " << ClassName() << "." << EidosTerminate(nullptr);
}

void EidosClass::AddSignatureForProperty(EidosPropertySignature_CSP p_property_signature)
{
#if DEBUG
	if (!dispatches_cached_)
		RaiseForDispatchUninitialized();
#endif
	
	EidosGlobalStringID property_id = p_property_signature->property_id_;
	std::string property_name = p_property_signature->property_name_;
	
	// We need to add the property to the class's property dispatch table
	if (property_id < (EidosGlobalStringID)property_signatures_dispatch_capacity_)
	{
		// The property id fits into our existing dispatch table, so we can just fill it in.
		// However, it is an error if this slot in the dispatch table is already in use.
		if (property_signatures_dispatch_[property_id])
			EIDOS_TERMINATION << "ERROR (EidosClass::AddSignatureForProperty): (internal error) dispatch table slot is already in use for property name '" << p_property_signature->property_name_ << "'." << EidosTerminate(nullptr);
		
		property_signatures_dispatch_[property_id] = p_property_signature;
	}
	else
	{
		// The property id does not fit into the existing dispatch table, so we need to realloc, zero
		// out all the new entries in the expanded dispatch table, and set the requested entry.  Note
		// that for dynamically generated property ids, the dispatch table might get a lot bigger!
		int32_t new_capacity = std::max(property_signatures_dispatch_capacity_, (int32_t)property_id) + 1;
		
		property_signatures_dispatch_ = (EidosPropertySignature_CSP *)realloc(property_signatures_dispatch_, new_capacity * sizeof(EidosPropertySignature_CSP));
		if (!property_signatures_dispatch_)
			EIDOS_TERMINATION << "ERROR (EidosClass::AddSignatureForProperty): allocation failed; you may need to raise the memory limit for SLiM." << EidosTerminate(nullptr);
		
		EIDOS_BZERO((void *)(property_signatures_dispatch_ + property_signatures_dispatch_capacity_), (new_capacity - property_signatures_dispatch_capacity_) * sizeof(EidosPropertySignature_CSP));
		property_signatures_dispatch_capacity_ = new_capacity;
		
		property_signatures_dispatch_[property_id] = p_property_signature;
	}
	
	// We also need to add it to the vector of property signatures kept by the class.  We do this by
	// simply calling Properties(), which returns a pointer to its internally allocated static vector
	// of properties, and then modifying that vector.  This is a pretty weird thing to do, and it is
	// not as general as it ought to be; if we add a property to a superclass, it is not added to the
	// vector of properties kept by a subclass, in the present design.  But it will work for now.
	// FIXME a more general design would be for each class to keep a mutable vector of its own properties,
	// and then have an EidosClass method that walks up the superclass chain, assembles and uniques a
	// vector of all methods, and sorts and returns that as a const vector, re-done on request every time.
	// The Properties() method is no longer a bottleneck for much, so something like that would be maybe ok.
	std::vector<EidosPropertySignature_CSP> *properties = Properties_MUTABLE();
	
	if (std::find_if(properties->begin(), properties->end(),
		[property_name](EidosPropertySignature_CSP property_signature) {
			return (property_signature->property_name_ == property_name);
		}) == properties->end())
	{
		properties->push_back(p_property_signature);
		
		std::sort(properties->begin(), properties->end(), CompareEidosPropertySignatures);
	}
}

const std::vector<EidosPropertySignature_CSP> *EidosClass::Properties(void) const
{
	// This just gets the mutable properties vector and returns it as a const properties vector instead.
	// This is the accessor used by everything except adding dynamic properties to classes.
	return Properties_MUTABLE();
}

std::vector<EidosPropertySignature_CSP> *EidosClass::Properties_MUTABLE(void) const
{
	static std::vector<EidosPropertySignature_CSP> *properties = nullptr;
	
	if (!properties)
	{
		THREAD_SAFETY_IN_ANY_PARALLEL("EidosClass::Properties(): not warmed up");
		
		properties = new std::vector<EidosPropertySignature_CSP>;
		
		std::sort(properties->begin(), properties->end(), CompareEidosPropertySignatures);
	}
	
	return properties;
}

const std::vector<EidosMethodSignature_CSP> *EidosClass::Methods(void) const
{
	static std::vector<EidosMethodSignature_CSP> *methods = nullptr;
	
	if (!methods)
	{
		THREAD_SAFETY_IN_ANY_PARALLEL("EidosClass::Methods(): not warmed up");
		
		methods = new std::vector<EidosMethodSignature_CSP>;
		
		methods->emplace_back((EidosClassMethodSignature *)(new EidosClassMethodSignature(gEidosStr_methodSignature, kEidosValueMaskVOID))->AddString_OSN("methodName", gStaticEidosValueNULL));
		methods->emplace_back((EidosClassMethodSignature *)(new EidosClassMethodSignature(gEidosStr_propertySignature, kEidosValueMaskVOID))->AddString_OSN("propertyName", gStaticEidosValueNULL));
		methods->emplace_back((EidosClassMethodSignature *)(new EidosClassMethodSignature(gEidosStr_size, kEidosValueMaskInt | kEidosValueMaskSingleton)));
		methods->emplace_back((EidosClassMethodSignature *)(new EidosClassMethodSignature(gEidosStr_length, kEidosValueMaskInt | kEidosValueMaskSingleton)));
		methods->emplace_back((EidosInstanceMethodSignature *)(new EidosInstanceMethodSignature(gEidosStr_str, kEidosValueMaskVOID)));
		methods->emplace_back((EidosInstanceMethodSignature *)(new EidosInstanceMethodSignature(gEidosStr_stringRepresentation, kEidosValueMaskString | kEidosValueMaskSingleton)));
		
		std::sort(methods->begin(), methods->end(), CompareEidosCallSignatures);
	}
	
	return methods;
}

const std::vector<EidosFunctionSignature_CSP> *EidosClass::Functions(void) const
{
	static std::vector<EidosFunctionSignature_CSP> *functions = nullptr;
	
	if (!functions)
	{
		THREAD_SAFETY_IN_ANY_PARALLEL("EidosClass::Functions(): not warmed up");
		
		functions = new std::vector<EidosFunctionSignature_CSP>;
		
		std::sort(functions->begin(), functions->end(), CompareEidosCallSignatures);
	}
	
	return functions;
}

EidosValue_SP EidosClass::ExecuteClassMethod(EidosGlobalStringID p_method_id, EidosValue_Object *p_target, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter) const
{
	switch (p_method_id)
	{
		case gEidosID_propertySignature:	return ExecuteMethod_propertySignature(p_method_id, p_target, p_arguments, p_interpreter);
		case gEidosID_methodSignature:		return ExecuteMethod_methodSignature(p_method_id, p_target, p_arguments, p_interpreter);
		case gEidosID_size:					return ExecuteMethod_size_length(p_method_id, p_target, p_arguments, p_interpreter);		// NOLINT(*-branch-clone) : intentional consecutive branches
		case gEidosID_length:				return ExecuteMethod_size_length(p_method_id, p_target, p_arguments, p_interpreter);
			
		default:
		{
			// Check whether the method call failed due to a bad subclass implementation
			const std::vector<EidosMethodSignature_CSP> *methods = Methods();
			const std::string &method_name = EidosStringRegistry::StringForGlobalStringID(p_method_id);
			
			for (const EidosMethodSignature_CSP &method_sig : *methods)
				if (method_sig->call_name_.compare(method_name) == 0)
					EIDOS_TERMINATION << "ERROR (EidosClass::ExecuteClassMethod for " << ClassName() << "): (internal error) method " << method_name << " was not handled by subclass." << EidosTerminate(nullptr);
			
			// Otherwise, we have an unrecognized method, so throw
			EIDOS_TERMINATION << "ERROR (EidosClass::ExecuteClassMethod for " << ClassNameForDisplay() << "): unrecognized method name " << method_name << "." << EidosTerminate(nullptr);
		}
	}
}

//	*********************	+ (void)propertySignature([Ns$ propertyName = NULL])
//
EidosValue_SP EidosClass::ExecuteMethod_propertySignature(EidosGlobalStringID p_method_id, EidosValue_Object *p_target, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter) const
{
#pragma unused (p_method_id, p_target, p_arguments, p_interpreter)
	
	// before writing anything, erase a progress line if we've got one up, to try to make a clean slate
	Eidos_EraseProgress();
	
	std::ostream &output_stream = p_interpreter.ExecutionOutputStream();
	bool property_name_specified = (p_arguments[0]->Type() == EidosValueType::kValueString);
	EidosValue *propertyName_value = (EidosValue *)p_arguments[0].get();
	const std::string &match_string = (property_name_specified ? ((EidosValue_String *)propertyName_value)->StringRefAtIndex_NOCAST(0, nullptr) : gEidosStr_empty_string);
	const std::vector<EidosPropertySignature_CSP> *properties = Properties();
	bool signature_found = false;
	
	for (const EidosPropertySignature_CSP &property_sig : *properties)
	{
		const std::string &property_name = property_sig->property_name_;
		
		if (property_name_specified && (property_name.compare(match_string) != 0))
			continue;
		
		if (!property_name_specified && (property_name.substr(0, 1).compare("_") == 0))
			continue;	// skip internal properties that start with an underscore, unless specifically requested
		
		output_stream << property_name << " " << property_sig->PropertySymbol() << " (" << StringForEidosValueMask(property_sig->value_mask_, property_sig->value_class_, "", nullptr) << ")" << std::endl;
		
		signature_found = true;
	}
	
	if (property_name_specified && !signature_found)
		output_stream << "No property found for '" << match_string << "'." << std::endl;
	
	return gStaticEidosValueVOID;
}

//	*********************	+ (void)methodSignature([Ns$ methodName = NULL])
//
EidosValue_SP EidosClass::ExecuteMethod_methodSignature(EidosGlobalStringID p_method_id, EidosValue_Object *p_target, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter) const
{
#pragma unused (p_method_id, p_target, p_arguments, p_interpreter)
	
	// before writing anything, erase a progress line if we've got one up, to try to make a clean slate
	Eidos_EraseProgress();
	
	EidosValue *methodName_value = p_arguments[0].get();
	std::ostream &output_stream = p_interpreter.ExecutionOutputStream();
	bool method_name_specified = (methodName_value->Type() == EidosValueType::kValueString);
	const std::string &match_string = (method_name_specified ? ((EidosValue_String *)methodName_value)->StringRefAtIndex_NOCAST(0, nullptr) : gEidosStr_empty_string);
	const std::vector<EidosMethodSignature_CSP> *methods = Methods();
	bool signature_found = false;
	
	// Output class methods first
	for (const EidosMethodSignature_CSP &method_sig : *methods)
	{
		if (!method_sig->is_class_method)
			continue;
		
		const std::string &method_name = method_sig->call_name_;
		
		if (method_name_specified && (method_name.compare(match_string) != 0))
			continue;
		
		if (!method_name_specified && (method_name.substr(0, 1).compare("_") == 0))
			continue;	// skip internal methods that start with an underscore, unless specifically requested
		
		output_stream << *method_sig << std::endl;
		signature_found = true;
	}
	
	// Then instance methods
	for (const EidosMethodSignature_CSP &method_sig : *methods)
	{
		if (method_sig->is_class_method)
			continue;
		
		const std::string &method_name = method_sig->call_name_;
		
		if (method_name_specified && (method_name.compare(match_string) != 0))
			continue;
		
		if (!method_name_specified && (method_name.substr(0, 1).compare("_") == 0))
			continue;	// skip internal methods that start with an underscore, unless specifically requested
		
		output_stream << *method_sig << std::endl;
		signature_found = true;
	}
	
	if (method_name_specified && !signature_found)
		output_stream << "No method signature found for '" << match_string << "'." << std::endl;
	
	return gStaticEidosValueVOID;
}

//	*********************	+ (integer$)size(void)
//	*********************	+ (integer$)length(void)
//
EidosValue_SP EidosClass::ExecuteMethod_size_length(EidosGlobalStringID p_method_id, EidosValue_Object *p_target, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter) const
{
#pragma unused (p_method_id, p_target, p_arguments, p_interpreter)
	
	return EidosValue_SP(new (gEidosValuePool->AllocateChunk()) EidosValue_Int(p_target->Count()));
}


#ifdef EIDOS_GUI
// We provide some support here for EidosTypeInterpreter to make code completion work with dynamic properties

void EidosClass::ClearDynamicSignatures(void)
{
	std::vector<EidosClass *> classes = EidosClass::RegisteredClasses(/* p_builtin */ true, /* p_context */ true);
	
	for (EidosClass *one_class : classes)
		one_class->dynamic_property_signatures_.clear();
}

void EidosClass::AddSignatureForProperty_TYPE_INTERPRETER(EidosPropertySignature_CSP p_property_signature)
{
	// if a dynamic property already exists with the given name, we assume it is the same, and just return
	for (EidosPropertySignature_CSP dynamic_property : dynamic_property_signatures_)
		if (dynamic_property->property_id_ == p_property_signature->property_id_)
			return;
	
	dynamic_property_signatures_.push_back(p_property_signature);
}

// This calls Properties() to get the built-in properties, and then adds the dynamic ones
std::vector<EidosPropertySignature_CSP> EidosClass::Properties_TYPE_INTERPRETER(void) const
{
	std::vector<EidosPropertySignature_CSP> properties = *Properties();		// make a local copy for ourselves to modify
	
	for (EidosPropertySignature_CSP dynamic_property : dynamic_property_signatures_)
		properties.push_back(dynamic_property);
	
	std::sort(properties.begin(), properties.end(), CompareEidosPropertySignatures);
	
	// We got properties from two places: the built-in properties of the class, and dynamic property
	// signatures.  Dynamic properties actually end up in both places sometimes: they get added to the
	// class itself (if execution has proceeded to the point where that happens), AND they get added
	// to the list of dynamic properties (by the type interpreter, which can do this even if execution
	// has not reached the point where the property actually exists yet).  This is good -- it means
	// that we know about the signature in two different ways that are valid at different places and
	// times.  But it also means that we can contain duplicates at this point, so we need to unique.
	// The uniquing needs to be done by name; the duplicates are different signature objects.
	auto unique_end_iter = std::unique(properties.begin(), properties.end(),
	[](const EidosPropertySignature_CSP& a, const EidosPropertySignature_CSP& b) {
		return a->property_name_ == b->property_name_;
	});
	properties.resize(std::distance(properties.begin(), unique_end_iter));
	
	return properties;
}

// This calls SignatureForProperty(), and then checks the dynamic ones if that failed
const EidosPropertySignature *EidosClass::SignatureForProperty_TYPE_INTERPRETER(EidosGlobalStringID p_property_id) const
{
	const EidosPropertySignature *signature = SignatureForProperty(p_property_id);
	
	if (signature)
		return signature;
	
	for (EidosPropertySignature_CSP dynamic_property : dynamic_property_signatures_)
		if (dynamic_property->property_id_ == p_property_id)
			return dynamic_property.get();
	
	return nullptr;
}

#endif	// EIDOS_GUI



































