// 0080f57c FUN_0080f57c size=581

void FUN_0080f57c(DWORD param_1)

{
  int *piVar1;
  int iVar2;
  undefined4 *unaff_EBX;
  undefined4 *in_FS_OFFSET;
  byte *local_44;
  int local_40;
  undefined4 local_3c;
  undefined1 local_38;
  DWORD local_34;
  undefined1 local_30;
  int local_2c;
  int local_28;
  undefined4 *in_stack_ffffffdc;
  undefined4 *puVar3;
  undefined4 *local_1c;
  undefined4 *local_18;
  undefined4 *local_14;
  undefined4 *local_c;
  undefined4 *local_8;
  
  local_14 = (undefined4 *)((int)register0x00000010 + -4);
  iVar2 = 8;
  do {
    local_8 = (undefined4 *)0x0;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  local_18 = (undefined4 *)&LAB_0080f7c1;
  local_1c = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_1c;
  if ((int)param_1 < -0x7ffdfff5) {
    if (param_1 == 0x8002000a) {
      local_14 = (undefined4 *)((int)register0x00000010 + -4);
      FUN_00806798((undefined4 *)PTR_PTR_008c3bbc,(int *)&local_c);
      piVar1 = FUN_0080c3ac((int *)PTR_DAT_0080ee98,'\x01',local_c);
      FUN_00804350((int)piVar1);
      goto LAB_0080f799;
    }
    if ((int)param_1 < -0x7ffdfffa) {
      if (param_1 == 0x80020005) {
        local_14 = (undefined4 *)((int)register0x00000010 + -4);
        FUN_0080f2f4();
        goto LAB_0080f799;
      }
      if (param_1 == 0x80004001) {
        local_14 = (undefined4 *)((int)register0x00000010 + -4);
        FUN_00806798((undefined4 *)PTR_PTR_008c3e4c,(int *)&local_18);
        piVar1 = FUN_0080c3ac((int *)PTR_DAT_0080f0f8,'\x01',local_18);
        FUN_00804350((int)piVar1);
        goto LAB_0080f799;
      }
      if (param_1 == 0x8000ffff) {
        local_14 = (undefined4 *)((int)register0x00000010 + -4);
        FUN_00806798((undefined4 *)PTR_PTR_008c3bb8,(int *)((int)register0x00000010 + -0x24));
        piVar1 = FUN_0080c3ac((int *)PTR_DAT_0080f1c4,'\x01',in_stack_ffffffdc);
        FUN_00804350((int)piVar1);
        goto LAB_0080f799;
      }
    }
    else {
      if (param_1 == 0x80020008) {
        local_14 = (undefined4 *)((int)register0x00000010 + -4);
        FUN_00806798((undefined4 *)PTR_PTR_008c4038,(int *)&local_8);
        piVar1 = FUN_0080c3ac((int *)PTR_DAT_0080ef60,'\x01',local_8);
        FUN_00804350((int)piVar1);
        goto LAB_0080f799;
      }
      if (param_1 == 0x80020009) {
        local_14 = (undefined4 *)((int)register0x00000010 + -4);
        FUN_0080f3e4();
        goto LAB_0080f799;
      }
    }
  }
  else {
    if (param_1 == 0x8002000b) {
      FUN_00806798((undefined4 *)PTR_PTR_008c3f58,(int *)((int)register0x00000010 + -0x10));
      piVar1 = FUN_0080c3ac((int *)PTR_DAT_0080efc4,'\x01',unaff_EBX);
      FUN_00804350((int)piVar1);
      goto LAB_0080f799;
    }
    if (param_1 == 0x8002000d) {
      local_14 = (undefined4 *)((int)register0x00000010 + -4);
      FUN_00806798((undefined4 *)PTR_PTR_008c40d4,(int *)&local_14);
      piVar1 = FUN_0080c3ac((int *)PTR_DAT_0080f028,'\x01',local_14);
      FUN_00804350((int)piVar1);
      goto LAB_0080f799;
    }
    if (param_1 == 0x8007000e) {
      local_14 = (undefined4 *)((int)register0x00000010 + -4);
      FUN_00806798((undefined4 *)PTR_PTR_008c3c3c,(int *)&local_1c);
      piVar1 = FUN_0080c3ac((int *)PTR_DAT_0080f15c,'\x01',local_1c);
      FUN_00804350((int)piVar1);
      goto LAB_0080f799;
    }
    if (param_1 == 0x80070057) {
      puVar3 = (undefined4 *)0x80f710;
      local_14 = (undefined4 *)((int)register0x00000010 + -4);
      FUN_00806798((undefined4 *)PTR_PTR_008c3c60,(int *)((int)register0x00000010 + -0x20));
      piVar1 = FUN_0080c3ac((int *)PTR_DAT_0080eefc,'\x01',puVar3);
      FUN_00804350((int)piVar1);
      goto LAB_0080f799;
    }
  }
  local_3c = *(undefined4 *)PTR_PTR_008c4050;
  local_38 = 0xb;
  local_30 = 0;
  local_34 = param_1;
  local_14 = (undefined4 *)((int)register0x00000010 + -4);
  FUN_0080bb80(param_1,&local_40);
  local_2c = local_40;
  puVar3 = &local_3c;
  in_stack_ffffffdc = (undefined4 *)0x2;
  local_28 = 0x80f785;
  FUN_00806798((undefined4 *)PTR_PTR_008c3d44,(int *)&local_44);
  local_28 = 0x80f794;
  iVar2 = FUN_0080c3e8((int)PTR_DAT_0080840c,'\x01',local_44,in_stack_ffffffdc,puVar3);
  local_28 = 0x80f799;
  FUN_00804350(iVar2);
LAB_0080f799:
  *in_FS_OFFSET = in_stack_ffffffdc;
  local_1c = (undefined4 *)&LAB_0080f7c8;
  FUN_00804958((int *)&local_44,2);
  FUN_00804958((int *)((int)register0x00000010 + -0x24),8);
  return;
}

