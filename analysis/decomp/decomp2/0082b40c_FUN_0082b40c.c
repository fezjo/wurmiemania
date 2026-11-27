// 0082b40c FUN_0082b40c size=690

void FUN_0082b40c(int *param_1,int *param_2,char param_3)

{
  undefined4 *puVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  int *piVar5;
  HGDIOBJ pvVar6;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  int local_43c;
  uint local_438;
  int local_434;
  HGDIOBJ local_430;
  undefined1 local_42c [10];
  int local_422;
  undefined4 local_41e;
  undefined2 local_41a;
  undefined2 local_418;
  undefined2 local_416;
  undefined2 local_414;
  tagPALETTEENTRY local_412 [256];
  
  FUN_0080315c((undefined4 *)local_42c,0xe,0);
  local_42c._0_2_ = 0x4d42;
  if (*(undefined4 **)(param_1[10] + 0x6c) == (undefined4 *)0x0) {
    FUN_0082a4c0((int)param_1);
    iVar2 = param_1[10];
    local_43c = 0;
    if (*(HANDLE *)(iVar2 + 0x14) != (HANDLE)0x0) {
      FUN_00826f24(*(HANDLE *)(iVar2 + 0x14),&local_434,&local_43c,*(uint *)(iVar2 + 0x50));
      if (*(char *)(iVar2 + 0x70) != '\0') {
        local_434 = 0xc;
        if (*(ushort *)(iVar2 + 0x3e) < 9) {
          local_434 = (1 << ((byte)*(ushort *)(iVar2 + 0x3e) & 0x1f)) * 3 + 0xc;
        }
      }
      local_43c = local_43c + local_434 + 0xe;
      FUN_0080315c((undefined4 *)local_42c,0xe,0);
      local_42c._0_2_ = 0x4d42;
      piVar5 = (int *)FUN_0082a298(param_1,extraout_EDX,extraout_ECX);
      FUN_00825dbc(piVar5,DAT_0082b6c0);
      pvVar6 = SelectObject(*(HDC *)(param_1[0xb] + 4),*(HGDIOBJ *)(iVar2 + 0x14));
      local_430 = (HGDIOBJ)FUN_008260e0((int)pvVar6);
      local_438 = GetDIBColorTable(*(HDC *)(param_1[0xb] + 4),0,0x100,(RGBQUAD *)local_412);
      SelectObject(*(HDC *)(param_1[0xb] + 4),local_430);
      uVar3 = *(uint *)(iVar2 + 0x50);
      if ((uVar3 != 0) && (uVar3 < local_438)) {
        local_438 = uVar3;
      }
      if ((((*(char *)(iVar2 + 0x70) == '\0') && (local_438 == 0)) && (*(int *)(iVar2 + 0x10) != 0))
         && (*(char *)(iVar2 + 0x71) == '\0')) {
        local_438 = FUN_00826874(*(HPALETTE *)(iVar2 + 0x10),local_412,0xff);
        if (8 < *(ushort *)(iVar2 + 0x3e)) {
          local_43c = local_43c + local_438 * 4;
          local_434 = local_434 + local_438 * 4;
        }
      }
      local_42c._2_4_ = local_43c;
      local_422 = local_434 + 0xe;
    }
    if (param_3 != '\0') {
      FUN_0081bab0(param_2,&local_43c,4);
    }
    if (local_43c != 0) {
      FUN_008293b0(iVar2 + 0x18);
      if (local_438 != 0) {
        if ((*(uint *)(iVar2 + 0x50) == 0) || (*(uint *)(iVar2 + 0x50) != local_438)) {
          *(uint *)(iVar2 + 0x50) = local_438;
        }
        if (*(char *)(iVar2 + 0x70) != '\0') {
          FUN_00826550((int)local_412,(int *)&local_438);
        }
      }
      if (*(char *)(iVar2 + 0x70) == '\0') {
        FUN_0081bab0(param_2,local_42c,0xe);
        FUN_0081bab0(param_2,iVar2 + 0x30,0x28);
        if ((8 < *(ushort *)(iVar2 + 0x3e)) && ((*(byte *)(iVar2 + 0x40) & 3) != 0)) {
          FUN_0081bab0(param_2,iVar2 + 0x58,0xc);
        }
      }
      else {
        local_41e = 0xc;
        local_41a = *(undefined2 *)(iVar2 + 0x34);
        local_418 = *(undefined2 *)(iVar2 + 0x38);
        local_416 = 1;
        local_414 = *(undefined2 *)(iVar2 + 0x3e);
        FUN_0081bab0(param_2,local_42c,0xe);
        FUN_0081bab0(param_2,&local_41e,0xc);
      }
      FUN_0081bab0(param_2,local_412,(byte)(&DAT_008c27b8)[*(byte *)(iVar2 + 0x70)] * local_438);
      FUN_0081bab0(param_2,*(undefined4 *)(iVar2 + 0x2c),*(int *)(iVar2 + 0x44));
    }
  }
  else {
    local_43c = (**(code **)**(undefined4 **)(param_1[10] + 0x6c))();
    if (param_3 != '\0') {
      FUN_0081bab0(param_2,&local_43c,4);
    }
    puVar1 = *(undefined4 **)(param_1[10] + 0x6c);
    uVar4 = (**(code **)*puVar1)();
    (**(code **)(*param_2 + 0x10))(param_2,puVar1[1],uVar4);
  }
  return;
}

