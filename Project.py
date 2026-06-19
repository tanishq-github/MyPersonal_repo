import tkinter as tk
from tkinter import messagebox, simpledialog
import os

NOTES_DIR = "notes"

if not os.path.exists(NOTES_DIR):
    os.makedirs(NOTES_DIR)


class NotesApp:
    def __init__(self, root):
        self.root = root
        self.root.title("Notes Manager")
        self.root.geometry("900x600")

        # Left panel
        left_frame = tk.Frame(root, width=250)
        left_frame.pack(side=tk.LEFT, fill=tk.Y, padx=5, pady=5)

        tk.Label(left_frame, text="Saved Notes",
                 font=("Arial", 12, "bold")).pack()

        self.notes_list = tk.Listbox(left_frame)
        self.notes_list.pack(fill=tk.BOTH, expand=True)
        self.notes_list.bind("<<ListboxSelect>>", self.load_selected_note)

        # Right panel
        right_frame = tk.Frame(root)
        right_frame.pack(side=tk.RIGHT, fill=tk.BOTH, expand=True)

        self.note_name_var = tk.StringVar()

        tk.Label(right_frame, text="Note Name").pack(anchor="w")

        self.note_name_entry = tk.Entry(
            right_frame,
            textvariable=self.note_name_var,
            font=("Arial", 12)
        )
        self.note_name_entry.pack(fill=tk.X, padx=5, pady=5)

        self.text_area = tk.Text(right_frame, font=("Arial", 12))
        self.text_area.pack(fill=tk.BOTH, expand=True, padx=5, pady=5)

        # Buttons
        button_frame = tk.Frame(right_frame)
        button_frame.pack(fill=tk.X)

        tk.Button(button_frame, text="New",
                  command=self.new_note).pack(side=tk.LEFT, padx=5)

        tk.Button(button_frame, text="Save",
                  command=self.save_note).pack(side=tk.LEFT, padx=5)

        tk.Button(button_frame, text="Delete",
                  command=self.delete_note).pack(side=tk.LEFT, padx=5)

        self.refresh_notes()

    def refresh_notes(self):
        self.notes_list.delete(0, tk.END)

        for file in sorted(os.listdir(NOTES_DIR)):
            if file.endswith(".txt"):
                self.notes_list.insert(tk.END, file[:-4])

    def save_note(self):
        note_name = self.note_name_var.get().strip()

        if not note_name:
            messagebox.showwarning("Warning", "Enter a note name.")
            return

        file_path = os.path.join(NOTES_DIR, note_name + ".txt")

        with open(file_path, "w", encoding="utf-8") as f:
            f.write(self.text_area.get("1.0", tk.END))

        self.refresh_notes()
        messagebox.showinfo("Success", "Note saved.")

    def load_selected_note(self, event=None):
        selection = self.notes_list.curselection()

        if not selection:
            return

        note_name = self.notes_list.get(selection[0])

        file_path = os.path.join(NOTES_DIR, note_name + ".txt")

        with open(file_path, "r", encoding="utf-8") as f:
            content = f.read()

        self.note_name_var.set(note_name)

        self.text_area.delete("1.0", tk.END)
        self.text_area.insert(tk.END, content)

    def delete_note(self):
        selection = self.notes_list.curselection()

        if not selection:
            messagebox.showwarning("Warning", "Select a note.")
            return

        note_name = self.notes_list.get(selection[0])

        if messagebox.askyesno("Confirm", f"Delete '{note_name}'?"):
            os.remove(os.path.join(NOTES_DIR, note_name + ".txt"))

            self.new_note()
            self.refresh_notes()

    def new_note(self):
        self.note_name_var.set("")
        self.text_area.delete("1.0", tk.END)


root = tk.Tk()
app = NotesApp(root)
root.mainloop()