// 0087ff24 FUN_0087ff24 size=85

void FUN_0087ff24(int *param_1,int param_2,char param_3,char param_4)

{
  if (param_3 != '\0') {
    if (((*(byte *)(param_1 + 0xf) & 1) == 0) && (*(char *)(param_2 + 0xfc) == '\0')) {
      (**(code **)(*param_1 + 0x44))(param_1,param_2);
      glCallList();
    }
    else {
      (**(code **)(*param_1 + 100))(param_1,param_2);
    }
  }
  if (param_4 != '\0') {
    (**(code **)(*param_1 + 0x6c))(param_1,0,*(int *)(param_1[0x18] + 0xc) + -1,param_2);
  }
  return;
}

