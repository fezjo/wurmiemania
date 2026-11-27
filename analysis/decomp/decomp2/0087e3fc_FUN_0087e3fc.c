// 0087e3fc FUN_0087e3fc size=624

void FUN_0087e3fc(int *param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  char cVar3;
  byte bVar4;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 uVar5;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  undefined4 extraout_EDX_05;
  undefined4 extraout_EDX_06;
  byte bVar6;
  undefined1 local_3c;
  bool local_38;
  float local_34 [3];
  float local_28 [3];
  undefined4 local_1c [4];
  
  bVar6 = *(byte *)(param_2 + 0x5a);
  if (1 < (byte)(bVar6 - 2)) {
    bVar4 = bVar6 - 2;
    if (1 < bVar6) {
      bVar4 = FUN_00804914("Unknown visibility culling option");
    }
    bVar6 = 1;
    goto LAB_0087e4c7;
  }
  if (bVar6 == 2) {
    if ((*(byte *)(param_1 + 0xf) & 8) == 0) {
      FUN_0087d5f0(param_1);
      FUN_0087d3d4((int)param_1,local_1c);
      cVar3 = FUN_00861b98();
      if (cVar3 == '\0') goto LAB_0087e44e;
      bVar6 = 0;
    }
    else {
LAB_0087e44e:
      bVar6 = 1;
    }
    local_38 = param_1[0x18] != 0;
  }
  else {
    FUN_0087d4e4(param_1,local_34);
    if (((*(byte *)(param_1 + 0xf) & 8) == 0) &&
       (cVar3 = FUN_00861c34(local_34,local_28), cVar3 != '\0')) {
      bVar6 = 0;
    }
    else {
      bVar6 = 1;
    }
    if ((bVar6 == 0) || (param_1[0x18] == 0)) {
      local_38 = false;
    }
    else {
      local_38 = true;
    }
  }
  bVar4 = local_38 | bVar6;
  if (bVar4 == 0) {
    return;
  }
LAB_0087e4c7:
  glPushMatrix(bVar4);
  if ((*(byte *)(param_1 + 0x15) & 1) != 0) {
    FUN_0087d1b4((int)param_1);
  }
  uVar1 = param_1[0xe];
  glMultMatrixf();
  uVar5 = extraout_EDX;
  if (*(char *)(param_2 + 0x58) == '\x01') {
    if (*(char *)(param_2 + 0xf9) == '\0') {
      glLoadName();
      uVar5 = extraout_EDX_01;
    }
    else {
      glPushName();
      uVar5 = extraout_EDX_00;
    }
  }
  local_3c = (undefined1)uVar1;
  if (bVar6 == 0) {
    if (((*(byte *)(param_1 + 0xf) & 4) == 0) ||
       (*(char *)(*(int *)(param_1[0x17] + 0x4c) + 0x10f) == '\0')) {
      (**(code **)(*param_1 + 0x68))(param_1,param_2,0,uVar1 & 0xff);
    }
    else {
      FUN_0086eb18(*(int *)(param_2 + 0x5c),CONCAT31((int3)((uint)uVar5 >> 8),5));
      (**(code **)(*param_1 + 0x68))(param_1,param_2,0,uVar1 & 0xff);
      FUN_0086eadc(*(int *)(param_2 + 0x5c),CONCAT31((int3)((uint)extraout_EDX_06 >> 8),5));
    }
  }
  else {
    if ((char)param_1[0x1b] != '\0') {
      FUN_0087d080(param_1,param_2);
      uVar5 = extraout_EDX_02;
    }
    iVar2 = param_1[0x21];
    if ((iVar2 == 0) || (*(int *)(iVar2 + 0xc) < 1)) {
      if ((*(byte *)(param_1 + 0xf) & 4) == 0) {
        (**(code **)(*param_1 + 0x68))
                  (param_1,param_2,1,CONCAT31((int3)((uint)iVar2 >> 8),local_3c));
      }
      else {
        FUN_0086eb18(*(int *)(param_2 + 0x5c),CONCAT31((int3)((uint)uVar5 >> 8),5));
        (**(code **)(*param_1 + 0x68))(param_1,param_2,1,uVar1 & 0xff);
        FUN_0086eadc(*(int *)(param_2 + 0x5c),CONCAT31((int3)((uint)extraout_EDX_05 >> 8),5));
      }
      if ((*(byte *)(param_1 + 0xf) & 2) != 0) {
        FUN_0086ee78(*(int *)(param_2 + 0x5c));
      }
    }
    else {
      glPushMatrix();
      FUN_0087f1a4(param_1[0x21],*(undefined4 *)(param_1[0x17] + 0x4c),param_2);
      glPopMatrix();
      glPushMatrix();
      if ((*(byte *)(param_1 + 0xf) & 4) == 0) {
        (**(code **)(*param_1 + 0x68))(param_1,param_2,1,uVar1 & 0xff);
      }
      else {
        FUN_0086eb18(*(int *)(param_2 + 0x5c),CONCAT31((int3)((uint)extraout_EDX_03 >> 8),5));
        (**(code **)(*param_1 + 0x68))(param_1,param_2,1,uVar1 & 0xff);
        FUN_0086eadc(*(int *)(param_2 + 0x5c),CONCAT31((int3)((uint)extraout_EDX_04 >> 8),5));
      }
      if ((*(byte *)(param_1 + 0xf) & 2) != 0) {
        FUN_0086ee78(*(int *)(param_2 + 0x5c));
      }
      FUN_0087f1fc(param_1[0x21],*(int *)(param_1[0x17] + 0x4c),param_2);
      glPopMatrix();
    }
  }
  if ((*(char *)(param_2 + 0x58) == '\x01') && (*(char *)(param_2 + 0xf9) != '\0')) {
    glPopName();
  }
  glPopMatrix();
  return;
}

