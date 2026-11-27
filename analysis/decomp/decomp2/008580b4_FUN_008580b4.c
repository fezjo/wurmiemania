// 008580b4 FUN_008580b4 size=478

int * FUN_008580b4(int *param_1,char param_2,int *param_3)

{
  undefined *puVar1;
  int iVar2;
  int *piVar3;
  HICON pHVar4;
  char *pcVar5;
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  char extraout_DL;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_fffffee0;
  undefined4 in_stack_fffffee4;
  byte local_105;
  CHAR aCStack_104 [255];
  char local_5;
  
  local_5 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_fffffee0,in_stack_fffffee4);
    param_3 = extraout_ECX;
    local_5 = extraout_DL;
  }
  FUN_00821a8c(param_1,'\0',param_3);
  puVar1 = PTR_DAT_008c3de8;
  if (*(short *)(PTR_DAT_008c3de8 + 2) == 0) {
    *(int **)(PTR_DAT_008c3de8 + 4) = param_1;
    *(undefined1 **)puVar1 = &LAB_00859834;
  }
  puVar1 = PTR_DAT_008c3ee8;
  if (*(short *)(PTR_DAT_008c3ee8 + 2) == 0) {
    *(int **)(PTR_DAT_008c3ee8 + 4) = param_1;
    *(code **)puVar1 = FUN_00859a2c;
  }
  *(undefined1 *)(param_1 + 0xd) = 0;
  iVar2 = FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX_00);
  param_1[0x24] = iVar2;
  iVar2 = FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX_01);
  param_1[0x2a] = iVar2;
  param_1[0x18] = 0;
  param_1[0x21] = 0;
  param_1[0x17] = -0xffffe8;
  param_1[0x1e] = 500;
  *(undefined1 *)(param_1 + 0x1f) = 1;
  param_1[0x20] = 0;
  param_1[0x1d] = 0x9c4;
  *(undefined1 *)(param_1 + 0x22) = 0;
  *(undefined1 *)((int)param_1 + 0x9d) = 1;
  *(undefined1 *)(param_1 + 0x2d) = 1;
  piVar3 = FUN_0082b7b4((int *)PTR_PTR_00823fe0,'\x01',extraout_ECX_02);
  param_1[0x26] = (int)piVar3;
  pHVar4 = LoadIconA(*(HINSTANCE *)PTR_DAT_008c3cb4,"MAINICON");
  FUN_0082bb84(piVar3,pHVar4);
  iVar2 = param_1[0x26];
  *(int **)(iVar2 + 0x14) = param_1;
  *(undefined1 **)(iVar2 + 0x10) = &LAB_00859fcc;
  GetModuleFileNameA(*(HMODULE *)PTR_DAT_008c3cb4,(LPSTR)&local_105,0x100);
  OemToCharA((LPCSTR)&local_105,(LPSTR)&local_105);
  pcVar5 = FUN_0080d1c0(&local_105,'\\');
  if (pcVar5 != (char *)0x0) {
    FUN_00809324((char *)&local_105,pcVar5 + 1);
  }
  pcVar5 = FUN_0080d1e8(&local_105,'.');
  if (pcVar5 != (char *)0x0) {
    *pcVar5 = '\0';
  }
  CharLowerA(aCStack_104);
  FUN_00804ba4(param_1 + 0x23,(char *)&local_105,0x100);
  if (*PTR_DAT_008c3b30 == '\0') {
    FUN_008583bc((int)param_1);
  }
  *(undefined1 *)((int)param_1 + 0x59) = 1;
  *(undefined1 *)((int)param_1 + 0x5a) = 1;
  *(undefined1 *)((int)param_1 + 0x5b) = 1;
  *(undefined1 *)((int)param_1 + 0x9e) = 1;
  param_1[0x28] = 0;
  FUN_0085a1a8((int)param_1);
  FUN_0085ab6c(param_1);
  if (local_5 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_fffffee0;
  }
  return param_1;
}

