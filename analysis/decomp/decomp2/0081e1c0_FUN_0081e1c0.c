// 0081e1c0 FUN_0081e1c0 size=178

void FUN_0081e1c0(undefined4 param_1,undefined4 param_2,uint param_3,int param_4)

{
  char cVar1;
  int *piVar2;
  uint extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (int *)0x0;
  local_c = (undefined4 *)0x0;
  puStack_14 = &LAB_0081e272;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  cVar1 = FUN_0081d170(*(int *)(param_4 + -4),param_2,param_3);
  if (cVar1 == '\r') {
    FUN_0081ebd0(*(int *)(param_4 + -4),extraout_EDX,extraout_ECX);
    FUN_008062d4(&local_8);
    FUN_0081617c(*(int **)(param_4 + -8),*(int *)(param_4 + -0xc),local_8);
  }
  else {
    iVar5 = *(int *)(*(int *)(param_4 + -4) + 0x18);
    iVar4 = *(int *)(param_4 + -0xc);
    puVar3 = (undefined4 *)0x0;
    FUN_0081dbe0(*(int *)(param_4 + -4),(int *)&local_c,extraout_ECX);
    piVar2 = FUN_0081c700((int *)PTR_PTR_0081c6a0,'\x01',*(int *)(param_4 + -8),local_c,puVar3,iVar4
                          ,iVar5);
    FUN_00819188(*(int **)(*(int *)(param_4 + -4) + 0x30),(int)piVar2);
  }
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_0081e279;
  puStack_14 = (undefined1 *)0x81e269;
  FUN_00804934((int *)&local_c);
  puStack_14 = (undefined1 *)0x81e271;
  FUN_008062d4(&local_8);
  return;
}

