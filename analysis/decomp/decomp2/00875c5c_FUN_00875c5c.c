// 00875c5c FUN_00875c5c size=253

void FUN_00875c5c(int *param_1,int *param_2)

{
  undefined4 uVar1;
  int *piVar2;
  
  if (param_2 == (int *)0x0) {
    *(undefined1 *)((int)param_1 + 0x22) = 1;
    FUN_00875dc0(param_1,(undefined4 *)0x0);
    *(undefined1 *)((int)param_1 + 0x21) = DAT_00875d5c;
  }
  else {
    uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_00872e94);
    if ((char)uVar1 == '\0') {
      uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_00823a9c);
      if ((char)uVar1 == '\0') {
        uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_00823bf0);
        if ((char)uVar1 == '\0') {
          FUN_0081995c(param_1,param_2);
        }
        else {
          (**(code **)(*(int *)param_1[9] + 8))((int *)param_1[9],param_2[3]);
        }
      }
      else {
        (**(code **)(*(int *)param_1[9] + 8))((int *)param_1[9],param_2);
      }
    }
    else if (param_1 != param_2) {
      *(char *)(param_1 + 10) = (char)param_2[10];
      *(char *)(param_1 + 7) = (char)param_2[7];
      *(undefined1 *)((int)param_1 + 0x1d) = *(undefined1 *)((int)param_2 + 0x1d);
      *(undefined1 *)((int)param_1 + 0x1e) = *(undefined1 *)((int)param_2 + 0x1e);
      *(char *)(param_1 + 0x12) = (char)param_2[0x12];
      *(undefined1 *)((int)param_1 + 0x1f) = *(undefined1 *)((int)param_2 + 0x1f);
      *(char *)(param_1 + 8) = (char)param_2[8];
      *(char *)(param_1 + 0xd) = (char)param_2[0xd];
      uVar1 = FUN_00876160((int)param_2);
      piVar2 = (int *)FUN_00876160((int)param_1);
      (**(code **)(*piVar2 + 8))(piVar2,uVar1);
      uVar1 = FUN_008761a0((int)param_2);
      piVar2 = (int *)FUN_008761a0((int)param_1);
      (**(code **)(*piVar2 + 8))(piVar2,uVar1);
      *(undefined1 *)((int)param_1 + 0x22) = *(undefined1 *)((int)param_2 + 0x22);
      FUN_00875dc0(param_1,(undefined4 *)param_2[9]);
      *(undefined1 *)((int)param_1 + 0x21) = DAT_00875d5c;
    }
  }
  return;
}

