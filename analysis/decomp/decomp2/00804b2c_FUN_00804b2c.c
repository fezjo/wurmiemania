// 00804b2c FUN_00804b2c size=44

void FUN_00804b2c(int *param_1,char *param_2)

{
  uint uVar1;
  char *pcVar2;
  
  uVar1 = 0;
  pcVar2 = param_2;
  if (param_2 != (char *)0x0) {
    for (; *pcVar2 != '\0'; pcVar2 = pcVar2 + 4) {
      if (pcVar2[1] == '\0') {
LAB_00804b4d:
        pcVar2 = pcVar2 + 1;
        break;
      }
      if (pcVar2[2] == '\0') {
LAB_00804b4c:
        pcVar2 = pcVar2 + 1;
        goto LAB_00804b4d;
      }
      if (pcVar2[3] == '\0') {
        pcVar2 = pcVar2 + 1;
        goto LAB_00804b4c;
      }
    }
    uVar1 = (int)pcVar2 - (int)param_2;
  }
  FUN_00804a24(param_1,(undefined4 *)param_2,uVar1);
  return;
}

