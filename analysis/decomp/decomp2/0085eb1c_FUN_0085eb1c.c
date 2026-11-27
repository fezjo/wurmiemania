// 0085eb1c FUN_0085eb1c size=760

void FUN_0085eb1c(int *param_1)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  MMRESULT MVar4;
  UINT_PTR uJoyID;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_58;
  undefined4 uStackY_54;
  undefined4 uVar5;
  byte local_2f;
  int local_24;
  
  (**(code **)(*param_1 + 0xc))();
  if ((((char)param_1[0x80d] != '\0') && (-1 < param_1[0x85a])) &&
     ((*(byte *)(param_1[0x80b] + 0x1c) & 0x10) == 0)) {
    uVar5 = *in_FS_OFFSET;
    *in_FS_OFFSET = (int)register0x00000010 + -0x4c;
    uStackY_54 = &LAB_0085ed4e;
    uStackY_58 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStackY_58;
    if (*(int *)(param_1[0x80b] + 0x38) == 0) {
LAB_0085ed44:
      *in_FS_OFFSET = uStackY_58;
      *in_FS_OFFSET = uVar5;
      if (param_1[0x809] == 0) {
        param_1[0x85b] = -1;
        iVar2 = 0;
        uJoyID = 0;
        do {
          FUN_0080315c(param_1 + 0x85c,0x194,0);
          uStackY_54 = (undefined1 *)0x85edbb;
          MVar4 = joyGetDevCapsA(uJoyID,(LPJOYCAPSA)(param_1 + 0x85c),0x194);
          if (MVar4 == 0) {
            if (iVar2 == param_1[0x85a]) {
              param_1[0x85b] = uJoyID;
              break;
            }
            iVar2 = iVar2 + 1;
          }
          uJoyID = uJoyID + 1;
        } while (uJoyID != 0x100);
        if (param_1[0x85b] != 0xffffffff) {
          uStackY_54 = (undefined1 *)0x85ee01;
          MVar4 = joyGetDevCapsA(param_1[0x85b],(LPJOYCAPSA)(param_1 + 0x85c),0x194);
          if (MVar4 == 0) {
            param_1[2] = param_1[0x86b];
          }
          else {
            param_1[0x85b] = -1;
          }
        }
      }
      return;
    }
    *(undefined1 *)((int)param_1 + 0x2161) = 0;
    param_1[0x859] = 0;
    piVar1 = *(int **)(param_1[0x80b] + 0x38);
    (**(code **)(*piVar1 + 0x10))();
    if (*(char *)((int)param_1 + 0x2161) == '\0') {
      *in_FS_OFFSET = piVar1;
      FUN_008043fc();
    }
    else {
      FUN_008062d4(param_1 + 0x809);
      piVar1 = *(int **)(param_1[0x80b] + 0x38);
      iVar2 = (**(code **)(*piVar1 + 0xc))();
      if (iVar2 == 0) {
        iVar2 = (**(code **)(*(int *)param_1[0x809] + 0xc))();
        if ((iVar2 == 0) && (param_1[2] = local_24, (local_2f & 1) != 0)) {
          *(undefined1 *)((int)param_1 + 0x2036) = 1;
        }
        FUN_008062d4(param_1 + 0x809);
        iVar2 = (**(code **)(**(int **)(param_1[0x80b] + 0x38) + 0xc))();
        if (iVar2 == 0) {
          param_1[5] = 1;
          param_1[6] = 0x110;
          uVar3 = FUN_0085dbac((int)param_1);
          if ((char)uVar3 != '\0') {
            FUN_0085ee50((int)param_1,(char)param_1[0x854]);
            iVar2 = 0;
            do {
              FUN_0085eebc((int)param_1,iVar2,param_1[iVar2 + 0x8c1]);
              iVar2 = iVar2 + 1;
            } while (iVar2 != 0x110);
            iVar2 = 0;
            do {
              FUN_0085ef34((int)param_1,iVar2,param_1[iVar2 + 0x9d1]);
              iVar2 = iVar2 + 1;
            } while (iVar2 != 0x110);
            FUN_00806318(param_1 + 0x80a,(int *)param_1[0x809]);
            goto LAB_0085ed44;
          }
          FUN_008062d4(param_1 + 0x809);
          *in_FS_OFFSET = uStackY_58;
          FUN_008043fc();
        }
        else {
          *in_FS_OFFSET = uStackY_58;
          FUN_008043fc();
        }
      }
      else {
        *in_FS_OFFSET = piVar1;
        FUN_008043fc();
      }
    }
  }
  return;
}

