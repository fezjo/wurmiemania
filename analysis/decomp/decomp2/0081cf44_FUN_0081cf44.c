// 0081cf44 FUN_0081cf44 size=264

void FUN_0081cf44(int *param_1)

{
  bool bVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_10;
  char *local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (char *)0x0;
  puStack_24 = &LAB_0081d053;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  iVar5 = param_1[0xc];
  local_8 = param_1;
  if (iVar5 == 0) {
    *in_FS_OFFSET = uStack_28;
    puStack_20 = &LAB_0081d05a;
    puStack_24 = (undefined1 *)0x81d052;
    FUN_00804934((int *)&local_c);
    return;
  }
  puStack_30 = &LAB_0081d036;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_10 = *(int *)(iVar5 + 8);
  if (-1 < local_10 + -1) {
    iVar5 = 0;
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    do {
      puVar2 = (undefined4 *)FUN_00819334((undefined4 *)local_8[0xc],iVar5);
      FUN_008049cc((int *)&local_c,puVar2[5]);
      (**(code **)(*local_8 + 0x20))(local_8,&local_c);
      iVar3 = FUN_0081c834(puVar2[2],local_c);
      iVar4 = FUN_00819334((undefined4 *)local_8[0xc],iVar5);
      FUN_0081cec8(iVar4);
      if (iVar3 == 0) {
        bVar1 = FUN_0081c758((int)puVar2);
        if (!bVar1) goto LAB_0081d00e;
        iVar3 = FUN_00819334((undefined4 *)local_8[0xc],iVar5);
        FUN_0081969c(DAT_008c5864,iVar3);
        FUN_00819480((int *)local_8[0xc],iVar5,0);
      }
      else {
LAB_0081d00e:
        (**(code **)*puVar2)(puVar2,iVar3);
      }
      iVar5 = iVar5 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  *in_FS_OFFSET = uStack_34;
  puStack_2c = (undefined1 *)0x81d03d;
  puStack_30 = (undefined1 *)0x81d035;
  FUN_0081d088((int)local_8);
  return;
}

