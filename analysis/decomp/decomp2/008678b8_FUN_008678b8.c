// 008678b8 FUN_008678b8 size=222

void FUN_008678b8(undefined *param_1,uint param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 *local_c;
  undefined2 local_6;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (undefined4 *)0x0;
  local_6 = (ushort)param_2;
  puStack_1c = &LAB_00867996;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if (DAT_008c33e0 == (code *)0x0) {
    iVar4 = 0;
    puVar1 = (undefined1 *)((int)register0x00000010 + -4);
    if ((DAT_008c33e8 != 0) &&
       (puVar1 = (undefined1 *)((int)register0x00000010 + -4), *(short *)(DAT_008c33e8 + 0x32) != 0)
       ) {
      iVar4 = (**(code **)(DAT_008c33e8 + 0x30))
                        (*(undefined4 *)(DAT_008c33e8 + 0x34),param_1,param_2 & 0xffff);
      puVar1 = puStack_18;
    }
    puStack_18 = puVar1;
    if (iVar4 == 0) {
      if (local_6 != 0xffff) {
        uVar2 = FUN_00809110(param_1);
        if ((char)uVar2 == '\0') {
          FUN_00804cb4((int *)&local_c,3);
          piVar3 = FUN_0080c3ac((int *)PTR_DAT_00807bec,'\x01',local_c);
          FUN_00804350((int)piVar3);
          goto LAB_00867980;
        }
      }
      FUN_0081bed0((int *)PTR_PTR_00817258,'\x01',param_1,local_6);
    }
  }
  else {
    puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
    (*DAT_008c33e0)(param_1,param_2);
  }
LAB_00867980:
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0086799d;
  puStack_1c = (undefined1 *)0x867995;
  FUN_00804934((int *)&local_c);
  return;
}

