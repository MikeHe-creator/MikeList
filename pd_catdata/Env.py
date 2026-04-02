import os, sys, venv, subprocess

def setup_venv(project_dir):
    venv_dir = os.path.join(project_dir, ".venv")
    if not os.path.exists(venv_dir):
        print(f"正在创建虚拟环境: {venv_dir}...")
        venv.create(venv_dir, with_pip=True)
    if sys.platform == "win32":
        python_exe = os.path.join(venv_dir, "Scripts", "python.exe")
    else:
        python_exe = os.path.join(venv_dir, "bin", "python")
    req_file = os.path.join(project_dir, "requirements.txt")
    if os.path.exists(req_file):
        print("正在安装依赖库，请稍候...")
        subprocess.check_call([python_exe, "-m", "pip", "install", "-r", req_file])
        print("环境初始化完成！")
    else:
        print("虚拟环境已存在，跳过初始化。")

if __name__ == "__main__":
    p_dir = os.path.dirname(os.path.abspath(__file__))
    setup_venv(p_dir)