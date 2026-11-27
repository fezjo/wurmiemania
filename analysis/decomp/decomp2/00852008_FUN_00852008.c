// 00852008 FUN_00852008 size=369

int * FUN_00852008(int *param_1,char param_2,int *param_3)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  char extraout_DL;
  char cVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar5;
  undefined4 in_stack_ffffffe0;
  undefined4 in_stack_ffffffe4;
  
  cVar4 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffe0,in_stack_ffffffe4);
    param_3 = extraout_ECX;
    cVar4 = extraout_DL;
  }
  FUN_00851614(param_1,'\0',param_3);
  param_1[0x14] = DAT_0085217c;
  FUN_0083982c(param_1,0);
  FUN_00839850(param_1,0);
  FUN_00839878(param_1,0x140);
  FUN_0083989c(param_1,0xf0);
  piVar1 = FUN_0082b7b4((int *)PTR_PTR_00823fe0,'\x01',extraout_ECX_00);
  param_1[0x90] = (int)piVar1;
  uVar5 = 0x31;
  uVar2 = (**(code **)PTR_DAT_008c3cd8)();
  (**(code **)(*piVar1 + 0x40))(piVar1,uVar2,*piVar1,uVar5);
  uVar2 = (**(code **)PTR_DAT_008c3cd8)();
  (**(code **)(*(int *)param_1[0x90] + 0x34))((int *)param_1[0x90],uVar2);
  iVar3 = param_1[0x90];
  *(int **)(iVar3 + 0x14) = param_1;
  *(undefined1 **)(iVar3 + 0x10) = &LAB_00852924;
  piVar1 = FUN_00825764((int *)PTR_PTR_00835384,'\x01',extraout_ECX_01);
  param_1[0x8e] = (int)piVar1;
  FUN_00838c98(piVar1,(int)param_1);
  *(undefined1 *)(param_1 + 0x8a) = DAT_00852180;
  *(undefined1 *)((int)param_1 + 0x229) = 2;
  *(undefined1 *)((int)param_1 + 0x22b) = 0;
  *(undefined1 *)((int)param_1 + 0x231) = 3;
  *(undefined1 *)(param_1 + 0x91) = 0;
  param_1[0x97] = *(int *)(DAT_008c5be0 + 0x40);
  *(undefined1 *)((int)param_1 + 0x235) = 1;
  iVar3 = FUN_00803acc(param_1);
  param_1[0x2e] = iVar3;
  *(undefined1 *)((int)param_1 + 0x2e1) = 0xff;
  param_1[0xbb] = 0;
  FUN_00852c88(param_1,0,extraout_ECX_02);
  FUN_0083a270((int)param_1,'\0');
  FUN_0083a1d8((int)param_1,'\0');
  FUN_008409c8((int)param_1,'\x01');
  FUN_008572ec(DAT_008c5be0,param_1);
  param_1[0xb9] = 10;
  if (cVar4 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = 0x32;
  }
  return param_1;
}

