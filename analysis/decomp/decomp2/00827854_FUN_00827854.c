// 00827854 FUN_00827854 size=135

void FUN_00827854(undefined4 *param_1,uint *param_2)

{
  int iVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int local_c;
  undefined4 local_8;
  
  local_c = 0;
  puStack_1c = (undefined1 *)0x82786f;
  local_8 = param_2;
  FUN_00804de4((int)param_2);
  puStack_20 = &LAB_008278db;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00808a2c((undefined *)local_8,&local_c);
  FUN_008049cc(&local_8,local_c);
  iVar2 = param_1[2] + -1;
  uVar3 = iVar2 == 0;
  if (-1 < iVar2) {
    do {
      iVar1 = FUN_00819334(param_1,iVar2);
      FUN_00804d40(*(uint **)(iVar1 + 4),local_8);
      if ((bool)uVar3) break;
      iVar2 = iVar2 + -1;
      uVar3 = iVar2 == -1;
    } while (!(bool)uVar3);
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_008278e2;
  puStack_20 = (undefined1 *)0x8278da;
  FUN_00804958(&local_c,2);
  return;
}

