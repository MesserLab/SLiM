//
//  individual.h
//  SLiM
//
//  Created by Ben Haller on 6/10/16.
//  Copyright (c) 2016-2026 Benjamin C. Haller.  All rights reserved.
//	A product of the Messer Lab, http://messerlab.org/slim/
//

//	This file is part of SLiM.
//
//	SLiM is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by
//	the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
//
//	SLiM is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
//	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for more details.
//
//	You should have received a copy of the GNU General Public License along with SLiM.  If not, see <http://www.gnu.org/licenses/>.

/*
 
 The class Individual is a simple placeholder for individual simulated organisms.  It is not used by SLiM's core engine at all;
 it is provided solely for scripting convenience, as a bag containing the two haplosomes associated with an individual.  This
 makes it easy to sample a subpopulation's individuals, rather than its haplosomes; to determine whether individuals have a given
 mutation on either of their haplosomes; and other similar tasks.
 
 Individuals are kept by Subpopulation, and have the same lifetime as the Subpopulation to which they belong.  Since they do not
 actually contain any information specific to a particular individual – just an index in the Subpopulation's haplosomes vector –
 they do not get deallocated and reallocated between cycles; the same object continues to represent individual #17 of the
 subpopulation for as long as that subpopulation exists.  This is safe because of the way that objects cannot live across code
 block boundaries in SLiM.  The tag values of particular Individual objects will persist between cycles, even though the
 individual that is conceptually represented has changed, but that is fine since those values are officially undefined until set.
 
 */

#ifndef __SLiM__individual__
#define __SLiM__individual__


#include "haplosome.h"

class Subpopulation;


class Individual_Class;
extern Individual_Class *gSLiM_Individual_Class;


// A global counter used to assign all Individual objects a unique ID.  Note this is shared by all species.
extern slim_pedigreeid_t gSLiM_next_pedigree_id;					// use SLiM_GetNextPedigreeID() instead

inline slim_pedigreeid_t SLiM_GetNextPedigreeID(void)
{
	// BCH 8/1/2026: the use of omp atomic should make locking unnecessary; each thread should get a unique value.
	
	slim_pedigreeid_t ret;
	
#pragma omp atomic capture
	ret = gSLiM_next_pedigree_id++;
	
	return ret;
}

inline void SLiM_ResetPedigreeIDCounter(void)
{
	// BCH 8/4/2026: this resets the pedigree ID counter to 0.  It is called when we load from a file, which
	// throws out all the old population data and reads new data in (perhaps with explicit pedigree IDs).
#pragma omp atomic write
	gSLiM_next_pedigree_id = 0;
}

inline void SLiM_UsedPedigreeID(slim_pedigreeid_t p_used_id)
{
	// BCH 8/4/2026: this updates gSLiM_next_pedigree_id to account for the fact that a given pedigree ID has
	// been used; the next pedigree ID generated must be at least one greater than the used ID.  This requires
	// a critical section, since the read-max-write operation cannot be done atomically, unfortunately; but
	// happily this only occurs in a couple of places in the code.  NOTE: right now this is only called when
	// single-threaded, so this is kind of moot, but it expresses the correct atomic semantics.
	
#pragma omp critical (UsedPedigreeID)
	{
		gSLiM_next_pedigree_id = std::max(gSLiM_next_pedigree_id, p_used_id + 1);
	}
}

// This struct contains all information for a single trait in a single individual.  In a multitrait
// model, each individual has a pointer to a buffer of these records, providing per-trait information.
// BCH 1/24/2026: This now contains two doubles, for better precision; the error with float was large.
typedef struct IndividualTraitInfo
{
	slim_phenotype_t phenotype_;	// the phenotypic value for a trait
	slim_trait_offset_t offset_;	// the individual offset combined in to produce a trait value
} IndividualTraitInfo;

class Individual : public EidosDictionaryUnretained
{
	//	This class has its copy constructor and assignment operator disabled, to prevent accidental copying.
	
private:
	typedef EidosDictionaryUnretained super;

#ifdef SLIMGUI
public:
#else
private:
#endif
	
	EidosValue_SP self_value_;						// cached EidosValue object for speed
	
#ifdef SLIMGUI
	// BCH 3/23/2025: color variables now only exist in SLiMgui, to save on memory footprint
	uint8_t color_set_;								// set to true if the color for the individual has been set
	uint8_t colorR_, colorG_, colorB_;				// cached color components from the color property
#endif
	
	// Pedigree-tracking ivars.  These are -1 if unknown, otherwise assigned sequentially from 0 counting upward.  They
	// uniquely identify individuals within the simulation, so that relatedness of individuals can be assessed.  They can
	// be accessed through the read-only pedigree properties.  These are only maintained if sim->pedigrees_enabled_ is on.
	// If these are maintained, haplosome pedigree IDs are also maintained in parallel; see haplosome.h.
	float mean_parent_age_;				// the mean age of this individual's parents; 0 if parentless, -1 in WF models
	slim_pedigreeid_t pedigree_id_;		// the id of this individual
	slim_pedigreeid_t pedigree_p1_;		// the id of parent 1
	slim_pedigreeid_t pedigree_p2_;		// the id of parent 2
	slim_pedigreeid_t pedigree_g1_;		// the id of grandparent 1
	slim_pedigreeid_t pedigree_g2_;		// the id of grandparent 2
	slim_pedigreeid_t pedigree_g3_;		// the id of grandparent 3
	slim_pedigreeid_t pedigree_g4_;		// the id of grandparent 4
	int32_t reproductive_output_;		// the number of offspring for which this individual has been a parent, so far
	
	// This holds the base tskit id used for haplosomes (nodes) belonging to this individual.  If the haplosome is
	// in 1st position (the first for its chromosome), its node id is tsk_node_id_base_; if it is in 2nd position
	// (the second for its chromosome), its node id is tsk_node_id_base_ + 1.  Since this is the same for all
	// haplosomes for a given individual, we store it here for space efficiency.  This is set up by the method
	// SetCurrentNewIndividual(), which creates the two new entries in the shared node table that are used by all
	// haplosomes for the individual.
	tsk_id_t /* int32_t */ tsk_node_id_base_;
	
public:
	
	// BCH 6 April 2017: making these ivars public; lots of other classes want to access them, but writing
	// accessors for them seems excessively complicated / slow, and friending the whole class is too invasive.
	// Basically I think of the Individual class as just being a struct-like bag in some aspects.
	
	uint8_t scratch_;					// available for use by algorithms
	IndividualSex sex_;					// must correspond to our position in the Subpopulation vector we live in
	unsigned int migrant_ : 1;			// T if the individual has migrated in the current cycle, F otherwise
	unsigned int killed_ : 1;			// T if the individual has been killed by killIndividuals(), F otherwise
	
	// note there are 4 bits free here for other logical flags
	
	unsigned tagL0_set_ : 1;			// T if tagL0 has been set by the user
	unsigned tagL0_value_ : 1;			// a user-defined tag value of logical type
	unsigned tagL1_set_ : 1;			// T if tagL1 has been set by the user
	unsigned tagL1_value_ : 1;			// a user-defined tag value of logical type
	unsigned tagL2_set_ : 1;			// T if tagL2 has been set by the user
	unsigned tagL2_value_ : 1;			// a user-defined tag value of logical type
	unsigned tagL3_set_ : 1;			// T if tagL3 has been set by the user
	unsigned tagL3_value_ : 1;			// a user-defined tag value of logical type
	unsigned tagL4_set_ : 1;			// T if tagL4 has been set by the user
	unsigned tagL4_value_ : 1;			// a user-defined tag value of logical type
	
	slim_usertag_t tag_value_;			// a user-defined tag value of integer type
	double tagF_value_;					// a user-defined tag value of float type
	
	slim_fitness_t fitness_scaling_ = (slim_fitness_t)1.0;		// the fitnessScaling property value
	slim_fitness_t cached_fitness_UNSAFE_;		// the last calculated fitness value for this individual; NaN for new offspring, 1.0 for new subpops
												// this is marked UNSAFE because Subpopulation's individual_cached_fitness_OVERRIDE_ flag can override
												// this value in constant-fitness models; that flag must be checked before using this cached value
#ifdef SLIMGUI
	slim_fitness_t cached_unscaled_fitness_;	// the last calculated fitness value for this individual, WITHOUT subpop fitnessScaling; used only in
												// in SLiMgui, which wants to exclude that scaling because it usually represents density-dependence
												// that confuses interpretation; note that individual_cached_fitness_OVERRIDE_ is not relevant to this
#endif
	
	Haplosome *hapbuffer_[2];			// *(hapbuffer_[2]), an internal buffer used to avoid allocation and increase memory locality
	Haplosome **haplosomes_;			// OWNED haplosomes; can point to hapbuffer_ or to an external malloced block
	slim_age_t age_;					// nonWF only: the age of the individual, in cycles; -1 in WF models
	
	slim_popsize_t index_;				// the individual index in that subpop (0-based, and not multiplied by 2)
	Subpopulation *subpopulation_;		// the subpop to which we belong; cannot be a reference because it changes on migration!
	
	// Per-trait information: trait offsets, trait values.  If the species has 0 traits, the pointer is
	// nullptr; if 1 trait, it points to trait_info_0_ for memory locality and to avoid mallocs; if 2+
	// trait, it points to an OWNED malloced buffer.  BCH 1/26/2026: optimizing the case where we have
	// a single trait and trait_info_ thus points to trait_info_0_ does not seem worthwhile at this time.
	IndividualTraitInfo trait_info_0_;
	IndividualTraitInfo *trait_info_;
	
	// Continuous space ivars.  These are effectively free tag values of type float, unless they are used by interactions.
	double spatial_x_, spatial_y_, spatial_z_;
	
	//
	//	This class should not be copied, in general, but the default copy constructor cannot be entirely
	//	disabled, because we want to keep instances of this class inside STL containers.  We therefore
	//	override it to log whenever it is called, to reduce the risk of unintentional copying.
	//
	Individual(const Individual &p_original) = delete;
	Individual& operator= (const Individual &p_original) = delete;						// no copy construction
	Individual(void) = delete;															// no null construction
	Individual(Subpopulation *p_subpopulation, slim_popsize_t p_individual_index, IndividualSex p_sex, slim_age_t p_age, slim_fitness_t p_fitness, float p_mean_parent_age);
	virtual ~Individual(void) override;
	
	template <const int f_one_fixed_trait_offset>
	void _InitializePerTraitInformation(void);
	
	inline __attribute__((always_inline)) void ClearColor(void) {
#ifdef SLIMGUI
		// BCH 3/23/2025: color variables now only exist in SLiMgui, to save on memory footprint
		color_set_ = false;
#endif
	}
	
	// PEDIGREE TRACKING
#pragma mark -
#pragma mark pedigree tracking
#pragma mark -
	
	// This sets the receiver up as a new individual, with a newly assigned pedigree id, and gets
	// parental and grandparental information from the supplied parents.
	inline __attribute__((always_inline)) void TrackParentage_Biparental(slim_pedigreeid_t p_pedigree_id, Individual &p_parent1, Individual &p_parent2)
	{
		pedigree_id_ = p_pedigree_id;
		
		// haplosome_id_ for all haplosomes should be set to (p_pedigree_id * 2) or (p_pedigree_id * 2 + 1)
		// that used to be done here, but with multiple chromosomes we do it when the haplosomes are made
		
		pedigree_p1_ = p_parent1.pedigree_id_;
		pedigree_p2_ = p_parent2.pedigree_id_;
		
		pedigree_g1_ = p_parent1.pedigree_p1_;
		pedigree_g2_ = p_parent1.pedigree_p2_;
		pedigree_g3_ = p_parent2.pedigree_p1_;
		pedigree_g4_ = p_parent2.pedigree_p2_;
		
		// Multiple threads might be incrementing these values in parallel, so we need atomicity
#pragma omp atomic update
		p_parent1.reproductive_output_++;
		
#pragma omp atomic update
		p_parent2.reproductive_output_++;
	}
	
	inline __attribute__((always_inline)) void RevokeParentage_Biparental(Individual &p_parent1, Individual &p_parent2)
	{
		// BCH 8/4/2026: Note that this will only be hit single-threaded, so atomicity and memory ordering
		// is not important; it happens when modifyChild() rejects a child, which doesn't happen in parallel
		p_parent1.reproductive_output_--;
		p_parent2.reproductive_output_--;
	}
	
	inline __attribute__((always_inline)) void TrackParentage_Uniparental(slim_pedigreeid_t p_pedigree_id, Individual &p_parent)
	{
		pedigree_id_ = p_pedigree_id;
		
		// haplosome_id_ for all haplosomes should be set to (p_pedigree_id * 2) or (p_pedigree_id * 2 + 1)
		// that used to be done here, but with multiple chromosomes we do it when the haplosomes are made
		
		pedigree_p1_ = p_parent.pedigree_id_;
		pedigree_p2_ = p_parent.pedigree_id_;
		
		pedigree_g1_ = p_parent.pedigree_p1_;
		pedigree_g2_ = p_parent.pedigree_p2_;
		pedigree_g3_ = p_parent.pedigree_p1_;
		pedigree_g4_ = p_parent.pedigree_p2_;
		
		// Multiple threads might be incrementing these values in parallel, so we need atomicity
#pragma omp atomic update
		p_parent.reproductive_output_ += 2;
	}
	
	inline __attribute__((always_inline)) void RevokeParentage_Uniparental(Individual &p_parent)
	{
		// BCH 8/4/2026: Note that this will only be hit single-threaded, so atomicity and memory ordering
		// is not important; it happens when modifyChild() rejects a child, which doesn't happen in parallel
		p_parent.reproductive_output_ -= 2;
	}
	
	// This alternative to TrackParentage() is used when the parents are not known, as in
	// addEmpty() and addRecombined(); the unset ivars are set to -1 by the Individual constructor
	inline __attribute__((always_inline)) void TrackParentage_Parentless(slim_pedigreeid_t p_pedigree_id)
	{
		pedigree_id_ = p_pedigree_id;
		
		// haplosome_id_ for all haplosomes should be set to (p_pedigree_id * 2) or (p_pedigree_id * 2 + 1)
		// that used to be done here, but with multiple chromosomes we do it when the haplosomes are made
	}
	
	inline __attribute__((always_inline)) void RevokeParentage_Parentless()
	{
		// just for parallel design, no parentage to revoke
	}
	
	// In the new multichromosome design, the individual is created with nullptr values for its haplosomes,
	// and then this method is used to add each new haplosome object after it is generated
#if DEBUG
	void AddHaplosomeAtIndex(Haplosome *p_haplosome, int p_index);
#else
	inline __attribute__((always_inline)) void AddHaplosomeAtIndex(Haplosome *p_haplosome, int p_index)
	{
		haplosomes_[p_index] = p_haplosome;
	}
#endif
	
	// Fetch specific haplosomes; used by haplosomesForChromosomes()
	void AppendHaplosomesForChromosomes(EidosValue_Object *vec, std::vector<slim_chromosome_index_t> &chromosome_indices, int64_t index, bool includeNulls) const;
	
	// Relatedness using pedigree data.  Most clients will use RelatednessToIndividual() and SharedParentCountWithIndividual;
	// _Relatedness() and _SharedParentCount() are internal API made public for unit testing.
	double RelatednessToIndividual(Individual &p_ind, ChromosomeType p_chromosome_type);
	static double _Relatedness(slim_pedigreeid_t A, slim_pedigreeid_t A_P1, slim_pedigreeid_t A_P2, slim_pedigreeid_t A_G1, slim_pedigreeid_t A_G2, slim_pedigreeid_t A_G3, slim_pedigreeid_t A_G4,
							   slim_pedigreeid_t B, slim_pedigreeid_t B_P1, slim_pedigreeid_t B_P2, slim_pedigreeid_t B_G1, slim_pedigreeid_t B_G2, slim_pedigreeid_t B_G3, slim_pedigreeid_t B_G4,
							   IndividualSex A_sex, IndividualSex B_sex, ChromosomeType p_chromosome_type);
	
	int SharedParentCountWithIndividual(Individual &p_ind);
	static int _SharedParentCount(slim_pedigreeid_t X_P1, slim_pedigreeid_t X_P2, slim_pedigreeid_t Y_P1, slim_pedigreeid_t Y_P2);
	
	inline __attribute__((always_inline)) slim_pedigreeid_t PedigreeID() const				{ return pedigree_id_; }
	inline __attribute__((always_inline)) void SetPedigreeID(slim_pedigreeid_t p_new_id)	{ pedigree_id_ = p_new_id; }	// should basically never be called
	inline __attribute__((always_inline)) slim_pedigreeid_t Parent1PedigreeID() const		{ return pedigree_p1_; }
	inline __attribute__((always_inline)) slim_pedigreeid_t Parent2PedigreeID() const		{ return pedigree_p2_; }
	inline __attribute__((always_inline)) void SetParentPedigreeID(slim_pedigreeid_t p1_new_id, slim_pedigreeid_t p2_new_id)		{ pedigree_p1_ = p1_new_id; pedigree_p2_ = p2_new_id; }	// also?
	inline __attribute__((always_inline)) int32_t ReproductiveOutput()				{ return reproductive_output_; }
	
	// Each individual reserves two consecutive nodes in the node table; these get/set the base tskit id for that 2-node block
	inline __attribute__((always_inline)) tsk_id_t TskitNodeIdBase(void) const { return tsk_node_id_base_; }
	inline __attribute__((always_inline)) void SetTskitNodeIdBase(tsk_id_t p_id) { tsk_node_id_base_ = p_id; }
	
	// Spatial position inheritance from a parent; should be called in every code path that generates an offspring from a parent
	inline __attribute__((always_inline)) void InheritSpatialPosition(int p_dimensionality, Individual *p_parent) {
		if (p_dimensionality > 0)
		{
			switch (p_dimensionality)
			{
				case 1:
					spatial_x_ = p_parent->spatial_x_;
					break;
				case 2:
					spatial_x_ = p_parent->spatial_x_;
					spatial_y_ = p_parent->spatial_y_;
					break;
				case 3:
					spatial_x_ = p_parent->spatial_x_;
					spatial_y_ = p_parent->spatial_y_;
					spatial_z_ = p_parent->spatial_z_;
					break;
			}
		}
	}
	
	// Individual-level output methods; used by outputIndividuals() and outputIndividualsToVCF()
	static void PrintIndividuals_SLiM(std::ostream &p_out, const Individual **p_individuals, int64_t p_individuals_count, Species &p_species, bool p_output_spatial_positions, bool p_output_ages, bool p_output_ancestral_nucs, bool p_output_pedigree_ids, bool p_output_object_tags, bool p_output_substitutions, Chromosome *p_focal_chromosome);
	static void PrintIndividuals_VCF(std::ostream &p_out, const Individual **p_individuals, int64_t p_individuals_count, Species &p_species, bool p_output_multiallelics, bool p_simplify_nucs, bool p_output_nonnucs, Chromosome *p_focal_chromosome, const std::string *p_individual_names);
	
	//
	// Eidos support
	//
	void GenerateCachedEidosValue(void);
	inline __attribute__((always_inline)) EidosValue_SP CachedEidosValue(void) { if (!self_value_) GenerateCachedEidosValue(); return self_value_; };
	
	virtual const EidosClass *Class(void) const override;
	virtual void Print(std::ostream &p_ostream) const override;
	
	virtual EidosValue_SP GetProperty(EidosGlobalStringID p_property_id) override;
	virtual void SetProperty(EidosGlobalStringID p_property_id, const EidosValue &p_value) override;
	
	virtual EidosValue_SP ExecuteInstanceMethod(EidosGlobalStringID p_method_id, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter) override;
	EidosValue_SP ExecuteMethod_containsMutations(EidosGlobalStringID p_method_id, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter);
	static EidosValue_SP ExecuteMethod_Accelerated_countOfMutationsOfType(EidosObject **p_elements, size_t p_elements_size, EidosGlobalStringID p_method_id, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter);
	EidosValue_SP ExecuteMethod_haplosomesForChromosomes(EidosGlobalStringID p_method_id, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter);
	EidosValue_SP ExecuteMethod_offsetForTrait(EidosGlobalStringID p_method_id, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter);
	EidosValue_SP ExecuteMethod_phenotypeForTrait(EidosGlobalStringID p_method_id, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter);
	EidosValue_SP ExecuteMethod_relatedness(EidosGlobalStringID p_method_id, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter);
	EidosValue_SP ExecuteMethod_sharedParentCount(EidosGlobalStringID p_method_id, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter);
	static EidosValue_SP ExecuteMethod_Accelerated_sumOfMutationsOfType(EidosObject **p_elements, size_t p_elements_size, EidosGlobalStringID p_method_id, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter);
	EidosValue_SP ExecuteMethod_uniqueMutationsOfType(EidosGlobalStringID p_method_id, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter);
	EidosValue_SP ExecuteMethod_mutationsFromHaplosomes(EidosGlobalStringID p_method_id, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter);
	
	// Accelerated property access; see class EidosObject for comments on this mechanism
	static EidosValue *GetProperty_Accelerated_index(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_pedigreeID(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_tagL0(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_tagL1(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_tagL2(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_tagL3(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_tagL4(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_tag(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_age(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_cachedFitness(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_reproductiveOutput(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_tagF(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_migrant(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_fitnessScaling(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_x(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_y(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_z(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_spatialPosition(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_subpopulation(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_haploidGenome1(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_haploidGenome1NonNull(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_haploidGenome2(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_haploidGenome2NonNull(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_haplosomes(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_haplosomesNonNull(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_TRAIT_VALUE(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	static EidosValue *GetProperty_Accelerated_TRAIT_OFFSET(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size);
	
	// Accelerated property writing; see class EidosObject for comments on this mechanism
	static void SetProperty_Accelerated_tag(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size, const EidosValue &p_source, size_t p_source_size);
	static void SetProperty_Accelerated_tagF(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size, const EidosValue &p_source, size_t p_source_size);
	static void SetProperty_Accelerated_tagL0(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size, const EidosValue &p_source, size_t p_source_size);
	static void SetProperty_Accelerated_tagL1(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size, const EidosValue &p_source, size_t p_source_size);
	static void SetProperty_Accelerated_tagL2(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size, const EidosValue &p_source, size_t p_source_size);
	static void SetProperty_Accelerated_tagL3(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size, const EidosValue &p_source, size_t p_source_size);
	static void SetProperty_Accelerated_tagL4(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size, const EidosValue &p_source, size_t p_source_size);
	static bool _SetFitnessScaling_1(double source_value, EidosObject **p_values, size_t p_values_size);
	static bool _SetFitnessScaling_N(const double *source_data, EidosObject **p_values, size_t p_values_size);
	static void SetProperty_Accelerated_fitnessScaling(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size, const EidosValue &p_source, size_t p_source_size);
	static void SetProperty_Accelerated_x(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size, const EidosValue &p_source, size_t p_source_size);
	static void SetProperty_Accelerated_y(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size, const EidosValue &p_source, size_t p_source_size);
	static void SetProperty_Accelerated_z(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size, const EidosValue &p_source, size_t p_source_size);
	static void SetProperty_Accelerated_color(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size, const EidosValue &p_source, size_t p_source_size);
	static void SetProperty_Accelerated_age(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size, const EidosValue &p_source, size_t p_source_size);
	static void SetProperty_Accelerated_TRAIT_VALUE(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size, const EidosValue &p_source, size_t p_source_size);
	static void SetProperty_Accelerated_TRAIT_OFFSET(EidosGlobalStringID p_property_id, EidosObject **p_values, size_t p_values_size, const EidosValue &p_source, size_t p_source_size);
	
	// These flags are used to minimize the work done by Subpopulation::SwapChildAndParentHaplosomes(); it only needs to
	// reset colors or dictionaries if they have ever been touched by the model.  These flags are set and never cleared.
	// BCH 5/24/2022: Note that these globals are shared across species, so if one species uses a given facility, all
	// species will suffer the associated speed penalty for it.  This is a bit unfortunate, but keeps the design simple.
	static bool s_any_individual_color_set_;
	static bool s_any_individual_dictionary_set_;
	static bool s_any_individual_tag_set_;
	static bool s_any_individual_tagF_set_;
	static bool s_any_individual_tagL_set_;
	static bool s_any_haplosome_tag_set_;
	static bool s_any_individual_fitness_scaling_set_;
	
	// phenotype demand for a single trait in a single individual, across a single chromosome; the result is
	// accumulated into the trait value of the focal individual, which must be set up with an initial value
	// see also the DemandPhenotype_X() methods in class Individual_Class, which call these methods
	template <const int f_haploid_cache_level, const bool f_use_nonneutral_cache, const bool f_additiveTrait, const bool f_callbacks, const bool f_singlecallback>
	void _IncorporateEffects_Haploid(Species *species, Haplosome *haplosome, Trait *trait, std::vector<SLiMEidosBlock*> &p_mutationEffect_callbacks);
	
	template <const bool f_use_nonneutral_cache, const bool f_additiveTrait, const bool f_callbacks, const bool f_singlecallback>
	void _IncorporateEffects_Hemizygous(Species *species, Haplosome *haplosome, Trait *trait, std::vector<SLiMEidosBlock*> &p_mutationEffect_callbacks);
	
	template <const bool f_use_nonneutral_cache, const bool f_additiveTrait, const bool f_callbacks, const bool f_singlecallback>
	void _IncorporateEffects_Diploid(Species *species, Haplosome *haplosome1, Haplosome *haplosome2, Trait *trait, std::vector<SLiMEidosBlock*> &p_mutationEffect_callbacks);
	
#if SLIM_USE_NONNEUTRAL_CACHES()
#if SLIM_USE_INDEPENDENT_DOMINANCE_CACHES()
	template <const bool f_additiveTrait>
	void _IncorporateEffects_IndependentDominance_Diploid(Haplosome *haplosome, slim_trait_index_t trait_index, MutRunInternalCacheIndex inddom_cache_index);
#endif
#endif
	
	// Debugging checkback for phenotype calculation; this is very slow, and does not use the non-neutral cache
	slim_phenotype_t _CheckPhenotypeForTrait(slim_trait_index_t trait_index);
	
	void _Check_IncorporateEffects_Haploid(const Species *species, const Haplosome *haplosome, Trait *trait, std::vector<SLiMEidosBlock*> &p_mutationEffect_callbacks) const;
	void _Check_IncorporateEffects_Hemizygous(const Species *species, const Haplosome *haplosome, Trait *trait, std::vector<SLiMEidosBlock*> &p_mutationEffect_callbacks) const;
	void _Check_IncorporateEffects_Diploid(const Species *species, const Haplosome *haplosome1, const Haplosome *haplosome2, Trait *trait, std::vector<SLiMEidosBlock*> &p_mutationEffect_callbacks) const;
	
	// for Subpopulation::ExecuteMethod_takeMigrants()
	friend Subpopulation;
};

class Individual_Class : public EidosDictionaryUnretained_Class
{
private:
	typedef EidosDictionaryUnretained_Class super;

public:
	Individual_Class(const Individual_Class &p_original) = delete;	// no copy-construct
	Individual_Class& operator=(const Individual_Class&) = delete;	// no copying
	inline Individual_Class(const std::string &p_class_name, EidosClass *p_superclass) : super(p_class_name, p_superclass) { }
	
	virtual std::vector<EidosPropertySignature_CSP> *Properties_MUTABLE(void) const override;	// use Properties() instead
	virtual const std::vector<EidosMethodSignature_CSP> *Methods(void) const override;
	
	virtual EidosValue_SP ExecuteClassMethod(EidosGlobalStringID p_method_id, EidosValue_Object *p_target, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter) const override;
	EidosValue_SP ExecuteMethod_setOffsetForTrait(EidosGlobalStringID p_method_id, EidosValue_Object *p_target, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter) const;
	EidosValue_SP ExecuteMethod_setPhenotypeForTrait(EidosGlobalStringID p_method_id, EidosValue_Object *p_target, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter) const;
	EidosValue_SP ExecuteMethod_outputIndividuals(EidosGlobalStringID p_method_id, EidosValue_Object *p_target, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter) const;
	EidosValue_SP ExecuteMethod_outputIndividualsToVCF(EidosGlobalStringID p_method_id, EidosValue_Object *p_target, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter) const;
	EidosValue_SP ExecuteMethod_readIndividualsFromVCF(EidosGlobalStringID p_method_id, EidosValue_Object *p_target, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter) const;
	EidosValue_SP ExecuteMethod_setSpatialPosition(EidosGlobalStringID p_method_id, EidosValue_Object *p_target, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter) const;
	EidosValue_SP ExecuteMethod_zygosityOfMutations(EidosGlobalStringID p_method_id, EidosValue_Object *p_target, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter) const;
	
	EidosValue_SP ExecuteMethod_calculateFitness(EidosGlobalStringID p_method_id, EidosValue_Object *p_target, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter) const;
	EidosValue_SP ExecuteMethod_calculatePhenotype(EidosGlobalStringID p_method_id, EidosValue_Object *p_target, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter) const;
	
	bool _MarkChromosomesAndMutations(const std::string &method_name, Species *species, EidosValue *mutations_value, std::vector<Mutation *> &focalMutations) const;
	double _CalculatePhenotype(Species *species, Individual *individual, Trait *trait, std::vector<Mutation *> &focalMutations, slim_trait_index_t trait_index, bool useBaselineOffset, bool useSubstitutionOffset, bool useIndividualOffset, const std::vector<SLiMEidosBlock*> &mutationEffect_callbacks) const;
	
	EidosValue_SP ExecuteMethod_demandPhenotypeForIndividuals(EidosGlobalStringID p_method_id, EidosValue_Object *p_target, const std::vector<EidosValue_SP> &p_arguments, EidosInterpreter &p_interpreter) const;
	
	// As the name suggests, this detects "pure-neutral" traits where the combination of the genetics of the
	// trait and callbacks affecting the trait together guarantee that all genetic effects on the trait are
	// neutral and no callbacks actually need to be called; and in such cases, it handles the trait itself and
	// removes it from the vector of traits experiencing demand.  Note that this still needs to factor in the
	// baseline and individual offsets for the trait, which can be non-neutral even in the "pure-neutral" case.
	// BEWARE: this can modify the vector demanded_trait_indices that is passed in to it!
	template <const bool f_force_recalc>
	static void _HandleDemandForPureNeutralTraits(Species *species, Individual **individuals_buffer, int individuals_count, std::vector<slim_trait_index_t> &demanded_trait_indices);
	
	// phenotype demand for all traits for a vector of target individuals, across all chromosomes
	// if f_force_recalc is true all values are recalculated; if false, only NAN trait values are recalculated
	// see also the methods class _IncorporateEffects_X() methods in class Individual, called by this method
	template <const bool f_force_recalc>
	static void DemandPhenotype_INDIVIDUALS(Species *species, Individual **individuals_buffer, int individuals_count, const std::vector<slim_trait_index_t> &p_trait_indices, const std::vector<SLiMEidosBlock*> &mutationEffect_callbacks);
	
	template <const bool f_force_recalc>
	static void DemandPhenotype_SUBPOP(Species *species, Subpopulation *subpop, const std::vector<slim_trait_index_t> &p_trait_indices, const std::vector<SLiMEidosBlock*> &p_subpop_mutationEffect_callbacks);
};


#endif /* defined(__SLiM__individual__) */













































