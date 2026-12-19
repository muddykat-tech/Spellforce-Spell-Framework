#include "sf_worker_logic_hook.h"
#include "../sf_hooks.h"
#include "sf_endspell_hook.h"
#include "../sf_wrappers.h"

extern SpellFunctions spellAPI;
extern EffectFunctions effectAPI;
extern ToolboxFunctions toolboxAPI;
extern BuildingFunctions buildingAPI;
extern FigureFunctions figureAPI;
extern IteratorFunctions iteratorAPI;
extern AiFunctions aiAPI;
extern RegistrationFunctions registrationAPI;

void terminate_job_spells(SF_CGdFigureJobs *_this, uint16_t figure_id)
{
    uint16_t spell_index = toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox, figure_id,
                                                          kGdSpellLineInvisibility, 0);
    if (spell_index == 0)
    {
        spell_index = toolboxAPI.getSpellIndexOfType(_this->CGdFigureToolBox, figure_id,
                                                     kGdSpellLineFeignDeath, 0);
    }
    if (spell_index != 0)
    {
        sf_endspell_hook(_this->CGdSpell, spell_index);
    }
}

//TODO - use registry instead of hardcode
static uint8_t getRacialSmallHQ(uint8_t race)
{
    uint8_t result = 0;
    switch (race)
    {
        case 1:
            result = 2;
            break;
        case 2:
            result = 41;
            break;
        case 3:
            result = 20;
            break;
        case 4:
            result = 73;
            break;
        case 5:
            result = 58;
            break;
        case 6:
            result = 85;
            break;
        default:
            break;
    }
    return result;
}
//NOTE SF_Coord here is used as two uint16_t
typedef void (__thiscall *startWalkingTo_ptr)(SF_CGdFigureJobs *_this, uint16_t figure_id, SF_CGdTargetData *target,
                                              SF_Coord *ranges, uint8_t walk_mode, uint32_t param5);
typedef uint32_t *(__thiscall *getObjectQueue_ptr)(void *CGdObject, uint16_t object_index);
typedef void (__thiscall *addToObjectQueue_ptr)(uint32_t *_this, uint16_t figure_index);

typedef void (__thiscall *doArtisanAnimation_ptr)(SF_CGdFigureJobs *_this, uint16_t figure_id);
typedef uint32_t (__thiscall *addResource_ptr)(SF_CGdPlayer *_this, uint16_t player_id, bool isLight,
                                               uint8_t resource_type,
                                               uint32_t amount);

typedef void (__thiscall *AC65_FUN_0074caf0_ptr)(void *autoclass65, uint16_t owner, uint16_t resource, uint16_t amount);
typedef void (__thiscall *AC30_FUN_006c3880_ptr)(void *autoclass30, uint16_t figure_id, uint8_t resource,
                                                 uint16_t amount);
typedef uint32_t *(*getGlobalAC65_ptr)(void);



startWalkingTo_ptr startWalkingTo;
getObjectQueue_ptr getObjectQueue;
addToObjectQueue_ptr addToObjectQueue;
doArtisanAnimation_ptr doArtisanAnimation;
addResource_ptr addResource;
extern getGlobalAC65_ptr getGlobalAC65;
AC65_FUN_0074caf0_ptr AC65_FUN_0074caf0;
AC30_FUN_006c3880_ptr AC30_FUN_006c3880;


void initialize_worker_logic_data_hooks()
{
    startWalkingTo = (startWalkingTo_ptr)ASI::AddrOf(0x2e3750);
    getObjectQueue = (getObjectQueue_ptr)ASI::AddrOf(0x31d7b0);
    addToObjectQueue = (addToObjectQueue_ptr)ASI::AddrOf(0x354be0);
    doArtisanAnimation = (doArtisanAnimation_ptr)ASI::AddrOf(0x2f0530);
    addResource = (addResource_ptr)ASI::AddrOf(0x2a2a80);

    AC65_FUN_0074caf0 = (AC65_FUN_0074caf0_ptr) (ASI::AddrOf(0x34caf0));
    AC30_FUN_006c3880 = (AC30_FUN_006c3880_ptr) (ASI::AddrOf(0x2c3880));



}
static void setupWalkToMonument(SF_CGdFigureJobs *_this, uint16_t figure_id, uint16_t monument_id)
{
    SF_Coord ranges = {1,1};
    SF_CGdTargetData t_data;
    t_data.entity_index = monument_id;
    t_data.entity_type = 3;
    t_data.position = {0,0};
    toolboxAPI.setFigureXData(_this->CGdFigureToolBox, figure_id, EFFECT_ENTITY_INDEX2, monument_id);
    startWalkingTo(_this, figure_id, &t_data, &ranges, 0, 1);
    uint32_t *unknown_list = getObjectQueue(_this->CGdObject, monument_id);
    addToObjectQueue(unknown_list, figure_id);
}

bool __thiscall onWoodcutterFinishJob(SF_CGdFigureJobs *_this, uint16_t figure_id)
{
    uint16_t job_id = _this->CGdFigure->figures[figure_id].current_job.GdJobId;
    uint8_t figure_task = _this->CGdFigure->figures[figure_id].current_job.task;
    uint8_t target_building_type = 0;
    uint16_t target_building = 0;
    uint32_t target_job = kGdJobWoodCutterWalkHome;
    if (figure_task == CGdFigureTask::TASK_WORKER)
    {
        uint8_t race = _this->CGdFigure->figures[figure_id].race;
        target_building_type = getRacialSmallHQ(race);
        if (target_building_type != 0)
        {
            target_building = buildingAPI.findClosestBuilding(_this->CGdBuildingToolBox,
                                                              _this->CGdFigure->figures[figure_id].position,
                                                              target_building_type,
                                                              _this->CGdFigure->figures[figure_id].owner, 0x19);
        }
    }
    else
    {
        uint8_t race = _this->CGdFigure->figures[figure_id].race;
        target_building_type = buildingAPI.getRacialSawmill(race);
        if (target_building_type != 0)
        {
            uint16_t owner = _this->CGdFigure->figures[figure_id].owner;
            uint16_t binding = _this->CGdFigure->figures[figure_id].building;
            uint16_t work_object = toolboxAPI.getFigureXData(_this->CGdFigureToolBox, figure_id,
                                                             EFFECT_ENTITY_INDEX2);
            if (work_object != 0 &&
                work_object < (uint16_t)(sizeof(_this->CGdObject->objects) /
                                         sizeof(_this->CGdObject->objects[0])))
            {
                target_building = buildingAPI.findClosestBuilding(
                    _this->CGdBuildingToolBox, _this->CGdObject->objects[work_object].pos,
                    target_building_type, owner, 0x19);
            }
            if (target_building == 0 && binding != 0)
            {
                target_building = buildingAPI.findClosestBuilding(
                    _this->CGdBuildingToolBox, _this->CGdBuilding->buildings[binding].position,
                    target_building_type, owner, 0x19);
            }
        }
    }
    if (target_building != 0)
    {
        target_job = kGdJobWoodCutterWalkToDeliverGood;
    }
    else
    {
        if (figure_task == CGdFigureTask::TASK_WORKER)
        {
            uint16_t monument_id, unused;
            monument_id = toolboxAPI.findClosestMonument(_this->CGdObjectToolBox, figure_id, &unused);
            if (monument_id == 0)
            {
                figureAPI.setJob(_this, figure_id, job_id);
                return false;
            }
            figureAPI.prepareJobTransition(_this, figure_id, job_id, target_job);
            terminate_job_spells(_this, figure_id);
            figureAPI.onStartJob(_this, figure_id, target_job);
            setupWalkToMonument(_this, figure_id, monument_id);
            return true;
        }
        else
        {
            target_building = _this->CGdFigure->figures[figure_id].building;
        }
    }
    figureAPI.prepareJobTransition(_this, figure_id, job_id, target_job);
    terminate_job_spells(_this, figure_id);
    figureAPI.onStartJob(_this, figure_id, target_job);
    if (target_job == kGdJobWoodCutterWalkToDeliverGood)
    {
        buildingAPI.addFigureToBuilding(_this->CGdBuildingToolBox, target_building, figure_id, 0);
    }
    toolboxAPI.setFigureXData(_this->CGdFigureToolBox, figure_id, WORKER_DELIVERY_BUILDING, target_building);
    toolboxAPI.setFigureXData(_this->CGdFigureToolBox, figure_id, EFFECT_ENTITY_INDEX2, 0);
    SF_Coord walk_pos = _this->CGdBuilding->buildings[target_building].position;
    figureAPI.setFigureWalkPos(_this, figure_id, &walk_pos, 0, 1);

    return true;
}

bool __thiscall onMinerFinishJob(SF_CGdFigureJobs *_this, uint16_t figure_id)
{
    uint16_t job_id = _this->CGdFigure->figures[figure_id].current_job.GdJobId;
    uint8_t figure_task = _this->CGdFigure->figures[figure_id].current_job.task;
    uint8_t target_building_type = 0;
    uint16_t target_building = 0;
    uint32_t target_job = kGdJobMinerWalkHome;
    if (figure_task == CGdFigureTask::TASK_WORKER)
    {
        uint8_t race = _this->CGdFigure->figures[figure_id].race;
        target_building_type = getRacialSmallHQ(race);
        if (target_building_type != 0)
        {
            target_building = buildingAPI.findClosestBuilding(_this->CGdBuildingToolBox,
                                                              _this->CGdFigure->figures[figure_id].position,
                                                              target_building_type,
                                                              _this->CGdFigure->figures[figure_id].owner, 0x19);
        }
    }
    else
    {
        uint8_t race = _this->CGdFigure->figures[figure_id].race;
        uint16_t building_index = _this->CGdFigure->figures[figure_id].building;
        if (buildingAPI.buildingIsMoonsilverMine(_this->CGdBuilding, building_index))
        {
            target_building = 0;
        }
        else
        {
            target_building_type = buildingAPI.getRacialSmelter(race);
            if (target_building_type != 0)
            {
                uint16_t owner = _this->CGdFigure->figures[figure_id].owner;
                uint16_t binding = _this->CGdFigure->figures[figure_id].building;
                SF_Coord work_point;
                work_point.X = toolboxAPI.getFigureXData(_this->CGdFigureToolBox, figure_id,
                                                         WORKER_HOST_BUILDING_POS_X);
                work_point.Y = toolboxAPI.getFigureXData(_this->CGdFigureToolBox, figure_id,
                                                         WORKER_HOST_BUILDING_POS_Y);
                // The miner's work point is already in XData: the JobMinerWork
                // tick writes the resource position on every iteration, so the
                // first pass always starts from it.
                target_building = buildingAPI.findClosestBuilding(
                    _this->CGdBuildingToolBox, work_point, target_building_type, owner, 0x19);
                if (target_building == 0 && binding != 0)
                {
                    target_building = buildingAPI.findClosestBuilding(
                        _this->CGdBuildingToolBox, _this->CGdBuilding->buildings[binding].position,
                        target_building_type, owner, 0x19);
                }
            }
        }
    }
    if (target_building != 0)
    {
        target_job = kGdJobMinerWalkToDeliverGood;
    }
    else
    {
        if (figure_task == CGdFigureTask::TASK_WORKER)
        {
            uint16_t monument_id, unused;
            monument_id = toolboxAPI.findClosestMonument(_this->CGdObjectToolBox, figure_id, &unused);
            if (monument_id == 0)
            {
                figureAPI.setJob(_this, figure_id, job_id);
                return false;
            }
            figureAPI.prepareJobTransition(_this, figure_id, job_id, target_job);
            terminate_job_spells(_this, figure_id);
            figureAPI.onStartJob(_this, figure_id, target_job);
            setupWalkToMonument(_this, figure_id, monument_id);
            return true;
        }
        else
        {
            target_building = _this->CGdFigure->figures[figure_id].building;
        }
    }
    figureAPI.prepareJobTransition(_this, figure_id, job_id, target_job);
    terminate_job_spells(_this, figure_id);
    figureAPI.onStartJob(_this, figure_id, target_job);
    if (target_job == kGdJobMinerWalkToDeliverGood)
    {
        buildingAPI.addFigureToBuilding(_this->CGdBuildingToolBox, target_building, figure_id, 0);
    }
    toolboxAPI.setFigureXData(_this->CGdFigureToolBox, figure_id, WORKER_DELIVERY_BUILDING, target_building);
    toolboxAPI.setFigureXData(_this->CGdFigureToolBox, figure_id, EFFECT_ENTITY_INDEX2, 0);
    SF_Coord walk_pos = _this->CGdBuilding->buildings[target_building].position;
    figureAPI.setFigureWalkPos(_this, figure_id, &walk_pos, 0, 1);

    return true;
}

bool __thiscall onStoneMinerFinishJob(SF_CGdFigureJobs *_this, uint16_t figure_id)
{
    uint16_t job_id = _this->CGdFigure->figures[figure_id].current_job.GdJobId;
    uint8_t figure_task = _this->CGdFigure->figures[figure_id].current_job.task;
    uint8_t target_building_type = 0;
    uint16_t target_building = 0;
    uint32_t target_job = kGdJobStoneMinerWalkHome;
    if (figure_task == CGdFigureTask::TASK_WORKER)
    {
        uint8_t race = _this->CGdFigure->figures[figure_id].race;
        target_building_type = getRacialSmallHQ(race);
        if (target_building_type != 0)
        {
            target_building = buildingAPI.findClosestBuilding(_this->CGdBuildingToolBox,
                                                              _this->CGdFigure->figures[figure_id].position,
                                                              target_building_type,
                                                              _this->CGdFigure->figures[figure_id].owner, 0x19);
        }
    }
    else
    {
        uint8_t race = _this->CGdFigure->figures[figure_id].race;
        target_building_type = buildingAPI.getRacialStonecutter(race);
        if (target_building_type != 0)
        {
            uint16_t owner = _this->CGdFigure->figures[figure_id].owner;
            uint16_t binding = _this->CGdFigure->figures[figure_id].building;
            uint16_t work_object = toolboxAPI.getFigureXData(_this->CGdFigureToolBox, figure_id,
                                                             EFFECT_ENTITY_INDEX2);
            if (work_object != 0 &&
                work_object < (uint16_t)(sizeof(_this->CGdObject->objects) /
                                         sizeof(_this->CGdObject->objects[0])))
            {
                target_building = buildingAPI.findClosestBuilding(
                    _this->CGdBuildingToolBox, _this->CGdObject->objects[work_object].pos,
                    target_building_type, owner, 0x19);
            }
            if (target_building == 0 && binding != 0)
            {
                target_building = buildingAPI.findClosestBuilding(
                    _this->CGdBuildingToolBox, _this->CGdBuilding->buildings[binding].position,
                    target_building_type, owner, 0x19);
            }
        }
    }
    if (target_building != 0)
    {
        target_job = kGdJobStoneMinerWalkToDeliverGood;
    }
    else
    {
        if (figure_task == CGdFigureTask::TASK_WORKER)
        {
            uint16_t monument_id, unused;
            monument_id = toolboxAPI.findClosestMonument(_this->CGdObjectToolBox, figure_id, &unused);
            if (monument_id == 0)
            {
                figureAPI.setJob(_this, figure_id, job_id);
                return false;
            }
            figureAPI.prepareJobTransition(_this, figure_id, job_id, target_job);
            terminate_job_spells(_this, figure_id);
            figureAPI.onStartJob(_this, figure_id, target_job);
            setupWalkToMonument(_this, figure_id, monument_id);
            return true;
        }
        else
        {
            target_building = _this->CGdFigure->figures[figure_id].building;
        }
    }
    figureAPI.prepareJobTransition(_this, figure_id, job_id, target_job);
    terminate_job_spells(_this, figure_id);
    figureAPI.onStartJob(_this, figure_id, target_job);
    if (target_job == kGdJobStoneMinerWalkToDeliverGood)
    {
        buildingAPI.addFigureToBuilding(_this->CGdBuildingToolBox, target_building, figure_id, 0);
    }
    toolboxAPI.setFigureXData(_this->CGdFigureToolBox, figure_id, WORKER_DELIVERY_BUILDING, target_building);
    toolboxAPI.setFigureXData(_this->CGdFigureToolBox, figure_id, EFFECT_ENTITY_INDEX2, 0);
    SF_Coord walk_pos = _this->CGdBuilding->buildings[target_building].position;
    figureAPI.setFigureWalkPos(_this, figure_id, &walk_pos, 0, 1);

    return true;
}

void __thiscall update_owner_resources(SF_CGdFigureJobs *_this, uint16_t owner, uint16_t figure_id,
                                       uint8_t resource_type, uint8_t amount)
{
    uint32_t *AC65 = getGlobalAC65();
    AC65_FUN_0074caf0(AC65, owner, 0, amount);
    AC30_FUN_006c3880(_this->AutoClass30, figure_id, resource_type, amount);
}

void __thiscall onCarpenterFinishJob(SF_CGdFigureJobs *_this, uint16_t figure_id)
{
    uint16_t building_id = _this->CGdFigure->figures[figure_id].building;
    uint8_t resource_type = 0;
    if ((_this->CGdBuilding->buildings[building_id].flags >> 1)&1)
    {
        int32_t tick_count = toolboxAPI.getFigureXData(_this->CGdFigureToolBox, figure_id, SPELL_TICK_COUNT_AUX);
        tick_count++;
        toolboxAPI.setFigureXData(_this->CGdFigureToolBox, figure_id, SPELL_TICK_COUNT, tick_count);
        if (tick_count == 0)
        {
            doArtisanAnimation(_this, figure_id);
            buildingAPI.setBuildingXData(_this->CGdBuildingToolBox, building_id, BUILDING_ANIM_START,
                                         _this->OpaqueClass->current_step);
            buildingAPI.setBuildingXData(_this->CGdBuildingToolBox, building_id, BUILDING_ANIM_LENGTH,
                                         _this->CGdFigure->figures[figure_id].to_do_count);
            return;
        }

        uint32_t queue_count = buildingAPI.getBuildingXData(_this->CGdBuildingToolBox, building_id,
                                                            BUILDING_QUEUE_COUNT);
        queue_count--;
        buildingAPI.setBuildingXData(_this->CGdBuildingToolBox, building_id, BUILDING_QUEUE_COUNT, queue_count);

        if (buildingAPI.buildingIsSawmill(_this->CGdBuilding, building_id))
        {
            resource_type = 1;
        }
        if (buildingAPI.buildingIsStonecutter(_this->CGdBuilding, building_id))
        {
            resource_type = 2;
        }
        uint8_t race = _this->CGdFigure->figures[figure_id].race;
        uint16_t owner = _this->CGdFigure->figures[figure_id].owner;
        bool side = ((race != 3) && (race != 2) && (race != 1));
        addResource(_this->CGdPlayer, owner, side, resource_type, 10);
        update_owner_resources(_this, owner, figure_id, resource_type, 10);
    }
    figureAPI.prepareJobTransition(_this, figure_id, _this->CGdFigure->figures[figure_id].current_job.GdJobId,
                                   kGdJobCarpenterSearchForWork);
    figureAPI.onStartJob(_this, figure_id, kGdJobCarpenterSearchForWork);
    terminate_job_spells(_this, figure_id);
    _this->CGdBuilding->buildings[building_id].flags &= (~4);
}
