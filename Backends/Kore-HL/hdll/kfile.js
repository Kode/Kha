const project = new Project('kha');

await project.addProject('../../../Kore');
project.addFile('../kinc-bridge/**');

project.addIncludeDir('../../../Tools/windows_x64/hl/include');
project.addLib('../../../Tools/windows_x64/hl/libhl');

project.addDefine('KINC_NO_MAIN');
project.addDefine('KINC_MULTITHREADED_AUDIO');
project.addDefine('KORE');
project.addDefine('KOREC');
project.addDefine('ROTATE90');
project.cStd = 'c11';
project.flatten();

resolve(project);
