// 0082b248 FUN_0082b248 size=340

void FUN_0082b248(int *param_1,byte param_2)

{
  int iVar1;
  undefined4 uVar2;
  HDC pHVar3;
  HBITMAP pHVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 *in_FS_OFFSET;
  byte bVar8;
  undefined4 uStack_7c;
  undefined4 local_61;
  undefined4 local_5d;
  undefined4 local_59;
  undefined4 local_4d;
  undefined4 local_49;
  undefined4 local_45;
  undefined4 local_41;
  undefined2 local_3d;
  ushort local_3b;
  undefined4 local_39;
  undefined4 local_21;
  undefined4 local_1d;
  undefined4 local_19;
  char local_d;
  HPALETTE local_c;
  int *local_8;
  
  bVar8 = 0;
  local_8 = param_1;
  uVar2 = FUN_0082a384((int)param_1);
  if (param_2 != (byte)uVar2) {
    if (param_2 == 0) {
      (**(code **)(*local_8 + 0x6c))(local_8,1);
    }
    else {
      if (param_2 != 8) {
        FUN_0080315c(&local_61,0x54,0);
        iVar1 = local_8[10];
        puVar6 = (undefined4 *)(iVar1 + 0x18);
        puVar7 = &local_61;
        for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
          *puVar7 = *puVar6;
          puVar6 = puVar6 + (uint)bVar8 * -2 + 1;
          puVar7 = puVar7 + (uint)bVar8 * -2 + 1;
        }
        local_d = '\0';
        local_4d = 0;
        local_49 = 0x28;
        local_45 = local_5d;
        local_41 = local_59;
        local_3d = 1;
        local_3b = (ushort)(byte)(&DAT_008c27af)[param_2];
        local_c = *(HPALETTE *)(iVar1 + 0x10);
        if (param_2 == 2) {
          local_c = DAT_008c588c;
        }
        else if (param_2 == 3) {
          pHVar3 = GetDC((HWND)0x0);
          pHVar3 = (HDC)FUN_008260e0((int)pHVar3);
          local_c = CreateHalftonePalette(pHVar3);
          local_d = '\x01';
          uStack_7c = 0x82b326;
          ReleaseDC((HWND)0x0,pHVar3);
        }
        else if (param_2 == 5) {
          local_39 = 3;
          local_21 = 0xf800;
          local_1d = 0x7e0;
          local_19 = 0x1f;
        }
        uStack_7c = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_7c;
        puVar6 = &local_61;
        pHVar4 = (HBITMAP)(**(code **)(*local_8 + 100))();
        FUN_00829e64((int)local_8,pHVar4,local_c,puVar6);
        *(bool *)((int)local_8 + 0x22) = local_c != (HPALETTE)0x0;
        *in_FS_OFFSET = uStack_7c;
        if (local_d != '\0') {
          uStack_7c = 0x82b394;
          DeleteObject(local_c);
        }
        return;
      }
      FUN_00825fa8((undefined4 *)PTR_PTR_008c3c9c);
    }
  }
  return;
}

