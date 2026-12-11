"""Run inside UnrealEditor-Cmd to create the project's original materials and map."""
import unreal

tools = unreal.AssetToolsHelpers.get_asset_tools()
for name, unlit in [('M_Surface', False), ('M_Glow', True)]:
    path = '/Game/Materials/' + name
    material = unreal.EditorAssetLibrary.load_asset(path) if unreal.EditorAssetLibrary.does_asset_exist(path) else None
    if material is None:
        material = tools.create_asset(name, '/Game/Materials', unreal.Material, unreal.MaterialFactoryNew())
        tint = unreal.MaterialEditingLibrary.create_material_expression(material, unreal.MaterialExpressionVectorParameter, -300, 0)
        tint.set_editor_property('parameter_name', 'Tint')
        tint.set_editor_property('default_value', unreal.LinearColor(.3, .5, .55, 1))
        if unlit:
            material.set_editor_property('shading_model', unreal.MaterialShadingModel.MSM_UNLIT)
            unreal.MaterialEditingLibrary.connect_material_property(tint, '', unreal.MaterialProperty.MP_EMISSIVE_COLOR)
        else:
            unreal.MaterialEditingLibrary.connect_material_property(tint, '', unreal.MaterialProperty.MP_BASE_COLOR)
            roughness = unreal.MaterialEditingLibrary.create_material_expression(material, unreal.MaterialExpressionConstant, -300, 150)
            roughness.set_editor_property('r', .6)
            unreal.MaterialEditingLibrary.connect_material_property(roughness, '', unreal.MaterialProperty.MP_ROUGHNESS)
        unreal.MaterialEditingLibrary.recompile_material(material)
        unreal.EditorAssetLibrary.save_asset(path, only_if_is_dirty=False)

if not unreal.EditorAssetLibrary.does_asset_exist('/Game/Maps/Arena'):
    level_editor = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
    if not level_editor.new_level('/Game/Maps/Arena'):
        raise RuntimeError('Could not create Arena level')
    unreal.EditorLevelLibrary.spawn_actor_from_class(unreal.PlayerStart, unreal.Vector(-700, 0, 120), unreal.Rotator())
    level_editor.save_current_level()
unreal.log('SANDBOX_CONTENT_READY')
