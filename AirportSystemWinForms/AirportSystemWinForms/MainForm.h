#pragma once

#include <msclr\marshal_cppstd.h>
#include "Airport.h"
#include "TariffForm.h"
#include "BuyTicketForm.h"
#include "PassengerInfoForm.h"
#include "StringUtils.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Text;
using namespace msclr::interop;

namespace AirportSystemWinForms {

    public ref class MainForm : public System::Windows::Forms::Form
    {
    public:
        MainForm(void)
        {
            InitializeComponent();
            airport = Airport::getInstance();
            this->Text = L"\u0421\u0438\u0441\u0442\u0435\u043c\u0430 \u0443\u043f\u0440\u0430\u0432\u043b\u0435\u043d\u0438\u044f \u0430\u044d\u0440\u043e\u043f\u043e\u0440\u0442\u043e\u043c";
            RefreshTariffsGrid();
            RefreshTicketsGrid();
        }

    protected:
        ~MainForm()
        {
            Airport::destroyInstance();
            if (components)
            {
                delete components;
            }
        }

    private:
        Airport* airport;
        System::Windows::Forms::DataGridView^ tariffsDataGridView;
        System::Windows::Forms::DataGridView^ ticketsDataGridView;
        System::Windows::Forms::MenuStrip^ menuStrip;
        System::Windows::Forms::ToolStripMenuItem^ fileToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ tariffsToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ ticketsToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ statisticsToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ saveToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ loadToolStripMenuItem;
        System::Windows::Forms::ToolStripMenuItem^ exitToolStripMenuItem;
        System::Windows::Forms::TabControl^ tabControl;
        System::Windows::Forms::TabPage^ tariffsTabPage;
        System::Windows::Forms::TabPage^ ticketsTabPage;
        System::Windows::Forms::Button^ addTariffButton;
        System::Windows::Forms::Button^ editTariffButton;
        System::Windows::Forms::Button^ deleteTariffButton;
        System::Windows::Forms::Button^ buyTicketButton;
        System::Windows::Forms::Button^ deleteTicketButton;
        System::Windows::Forms::Button^ refreshButton;
        System::ComponentModel::Container^ components;

        void InitializeComponent(void)
        {
            this->tariffsDataGridView = gcnew System::Windows::Forms::DataGridView();
            this->ticketsDataGridView = gcnew System::Windows::Forms::DataGridView();
            this->menuStrip = gcnew System::Windows::Forms::MenuStrip();
            this->fileToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
            this->tariffsToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
            this->ticketsToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
            this->statisticsToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
            this->saveToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
            this->loadToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
            this->exitToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
            this->tabControl = gcnew System::Windows::Forms::TabControl();
            this->tariffsTabPage = gcnew System::Windows::Forms::TabPage();
            this->ticketsTabPage = gcnew System::Windows::Forms::TabPage();
            this->addTariffButton = gcnew System::Windows::Forms::Button();
            this->editTariffButton = gcnew System::Windows::Forms::Button();
            this->deleteTariffButton = gcnew System::Windows::Forms::Button();
            this->buyTicketButton = gcnew System::Windows::Forms::Button();
            this->deleteTicketButton = gcnew System::Windows::Forms::Button();
            this->refreshButton = gcnew System::Windows::Forms::Button();

            // tariffsDataGridView
            this->tariffsDataGridView->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
            this->tariffsDataGridView->Location = System::Drawing::Point(12, 41);
            this->tariffsDataGridView->Name = L"tariffsDataGridView";
            this->tariffsDataGridView->Size = System::Drawing::Size(760, 300);
            this->tariffsDataGridView->TabIndex = 0;
            this->tariffsDataGridView->ReadOnly = true;
            this->tariffsDataGridView->AllowUserToAddRows = false;
            this->tariffsDataGridView->AllowUserToDeleteRows = false;
            this->tariffsDataGridView->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            this->tariffsDataGridView->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            this->tariffsDataGridView->MultiSelect = false;

            // ticketsDataGridView
            this->ticketsDataGridView->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
            this->ticketsDataGridView->Location = System::Drawing::Point(12, 41);
            this->ticketsDataGridView->Name = L"ticketsDataGridView";
            this->ticketsDataGridView->Size = System::Drawing::Size(760, 300);
            this->ticketsDataGridView->TabIndex = 0;
            this->ticketsDataGridView->ReadOnly = true;
            this->ticketsDataGridView->AllowUserToAddRows = false;
            this->ticketsDataGridView->AllowUserToDeleteRows = false;
            this->ticketsDataGridView->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            this->ticketsDataGridView->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            this->ticketsDataGridView->MultiSelect = false;
            this->ticketsDataGridView->CellDoubleClick += gcnew DataGridViewCellEventHandler(this, &MainForm::ticketsDataGridView_CellDoubleClick);

            // menuStrip
            this->menuStrip->Items->AddRange(gcnew cli::array<System::Windows::Forms::ToolStripItem^>(1) { this->fileToolStripMenuItem });
            this->menuStrip->Location = System::Drawing::Point(0, 0);
            this->menuStrip->Name = L"menuStrip";
            this->menuStrip->Size = System::Drawing::Size(784, 24);
            this->menuStrip->TabIndex = 1;
            this->menuStrip->Text = L"menuStrip";

            // fileToolStripMenuItem
            this->fileToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array<System::Windows::Forms::ToolStripItem^>(6) {
                this->tariffsToolStripMenuItem,
                    this->ticketsToolStripMenuItem,
                    this->statisticsToolStripMenuItem,
                    this->saveToolStripMenuItem,
                    this->loadToolStripMenuItem,
                    this->exitToolStripMenuItem
            });
            this->fileToolStripMenuItem->Name = L"fileToolStripMenuItem";
            this->fileToolStripMenuItem->Size = System::Drawing::Size(44, 20);
            this->fileToolStripMenuItem->Text = L"\u0424\u0430\u0439\u043b";

            // tariffsToolStripMenuItem
            this->tariffsToolStripMenuItem->Name = L"tariffsToolStripMenuItem";
            this->tariffsToolStripMenuItem->Size = System::Drawing::Size(152, 22);
            this->tariffsToolStripMenuItem->Text = L"\u0422\u0430\u0440\u0438\u0444\u044b";
            this->tariffsToolStripMenuItem->Click += gcnew System::EventHandler(this, &MainForm::tariffsToolStripMenuItem_Click);

            // ticketsToolStripMenuItem
            this->ticketsToolStripMenuItem->Name = L"ticketsToolStripMenuItem";
            this->ticketsToolStripMenuItem->Size = System::Drawing::Size(152, 22);
            this->ticketsToolStripMenuItem->Text = L"\u0411\u0438\u043b\u0435\u0442\u044b";
            this->ticketsToolStripMenuItem->Click += gcnew System::EventHandler(this, &MainForm::ticketsToolStripMenuItem_Click);

            // statisticsToolStripMenuItem
            this->statisticsToolStripMenuItem->Name = L"statisticsToolStripMenuItem";
            this->statisticsToolStripMenuItem->Size = System::Drawing::Size(152, 22);
            this->statisticsToolStripMenuItem->Text = L"\u0421\u0442\u0430\u0442\u0438\u0441\u0442\u0438\u043a\u0430";
            this->statisticsToolStripMenuItem->Click += gcnew System::EventHandler(this, &MainForm::statisticsToolStripMenuItem_Click);

            // saveToolStripMenuItem
            this->saveToolStripMenuItem->Name = L"saveToolStripMenuItem";
            this->saveToolStripMenuItem->Size = System::Drawing::Size(152, 22);
            this->saveToolStripMenuItem->Text = L"\u0421\u043e\u0445\u0440\u0430\u043d\u0438\u0442\u044c";
            this->saveToolStripMenuItem->Click += gcnew System::EventHandler(this, &MainForm::saveToolStripMenuItem_Click);

            // loadToolStripMenuItem
            this->loadToolStripMenuItem->Name = L"loadToolStripMenuItem";
            this->loadToolStripMenuItem->Size = System::Drawing::Size(152, 22);
            this->loadToolStripMenuItem->Text = L"\u0417\u0430\u0433\u0440\u0443\u0437\u0438\u0442\u044c";
            this->loadToolStripMenuItem->Click += gcnew System::EventHandler(this, &MainForm::loadToolStripMenuItem_Click);

            // exitToolStripMenuItem
            this->exitToolStripMenuItem->Name = L"exitToolStripMenuItem";
            this->exitToolStripMenuItem->Size = System::Drawing::Size(152, 22);
            this->exitToolStripMenuItem->Text = L"\u0412\u044b\u0445\u043e\u0434";
            this->exitToolStripMenuItem->Click += gcnew System::EventHandler(this, &MainForm::exitToolStripMenuItem_Click);

            // tabControl
            this->tabControl->Controls->Add(this->tariffsTabPage);
            this->tabControl->Controls->Add(this->ticketsTabPage);
            this->tabControl->Location = System::Drawing::Point(12, 27);
            this->tabControl->Name = L"tabControl";
            this->tabControl->SelectedIndex = 0;
            this->tabControl->Size = System::Drawing::Size(760, 400);
            this->tabControl->TabIndex = 2;

            // tariffsTabPage
            this->tariffsTabPage->Controls->Add(this->editTariffButton);
            this->tariffsTabPage->Controls->Add(this->deleteTariffButton);
            this->tariffsTabPage->Controls->Add(this->addTariffButton);
            this->tariffsTabPage->Controls->Add(this->tariffsDataGridView);
            this->tariffsTabPage->Location = System::Drawing::Point(4, 22);
            this->tariffsTabPage->Name = L"tariffsTabPage";
            this->tariffsTabPage->Padding = System::Windows::Forms::Padding(3);
            this->tariffsTabPage->Size = System::Drawing::Size(752, 374);
            this->tariffsTabPage->TabIndex = 0;
            this->tariffsTabPage->Text = L"\u0422\u0430\u0440\u0438\u0444\u044b";
            this->tariffsTabPage->UseVisualStyleBackColor = true;

            // ticketsTabPage
            this->ticketsTabPage->Controls->Add(this->deleteTicketButton);
            this->ticketsTabPage->Controls->Add(this->buyTicketButton);
            this->ticketsTabPage->Controls->Add(this->ticketsDataGridView);
            this->ticketsTabPage->Location = System::Drawing::Point(4, 22);
            this->ticketsTabPage->Name = L"ticketsTabPage";
            this->ticketsTabPage->Padding = System::Windows::Forms::Padding(3);
            this->ticketsTabPage->Size = System::Drawing::Size(752, 374);
            this->ticketsTabPage->TabIndex = 1;
            this->ticketsTabPage->Text = L"\u0411\u0438\u043b\u0435\u0442\u044b";
            this->ticketsTabPage->UseVisualStyleBackColor = true;

            // addTariffButton
            this->addTariffButton->Location = System::Drawing::Point(12, 347);
            this->addTariffButton->Name = L"addTariffButton";
            this->addTariffButton->Size = System::Drawing::Size(120, 23);
            this->addTariffButton->TabIndex = 1;
            this->addTariffButton->Text = L"\u0414\u043e\u0431\u0430\u0432\u0438\u0442\u044c \u0442\u0430\u0440\u0438\u0444";
            this->addTariffButton->UseVisualStyleBackColor = true;
            this->addTariffButton->Click += gcnew System::EventHandler(this, &MainForm::addTariffButton_Click);

            // editTariffButton
            this->editTariffButton->Location = System::Drawing::Point(138, 347);
            this->editTariffButton->Name = L"editTariffButton";
            this->editTariffButton->Size = System::Drawing::Size(120, 23);
            this->editTariffButton->TabIndex = 2;
            this->editTariffButton->Text = L"\u0420\u0435\u0434\u0430\u043a\u0442\u0438\u0440\u043e\u0432\u0430\u0442\u044c \u0442\u0430\u0440\u0438\u0444";
            this->editTariffButton->UseVisualStyleBackColor = true;
            this->editTariffButton->Click += gcnew System::EventHandler(this, &MainForm::editTariffButton_Click);

            // deleteTariffButton
            this->deleteTariffButton->Location = System::Drawing::Point(264, 347);
            this->deleteTariffButton->Name = L"deleteTariffButton";
            this->deleteTariffButton->Size = System::Drawing::Size(120, 23);
            this->deleteTariffButton->TabIndex = 2;
            this->deleteTariffButton->Text = L"\u0423\u0434\u0430\u043b\u0438\u0442\u044c \u0442\u0430\u0440\u0438\u0444";
            this->deleteTariffButton->UseVisualStyleBackColor = true;
            this->deleteTariffButton->Click += gcnew System::EventHandler(this, &MainForm::deleteTariffButton_Click);

            // deleteTicketButton
            this->deleteTicketButton->Location = System::Drawing::Point(138, 347);
            this->deleteTicketButton->Name = L"deleteTicketButton";
            this->deleteTicketButton->Size = System::Drawing::Size(120, 23);
            this->deleteTicketButton->TabIndex = 2;
            this->deleteTicketButton->Text = L"\u0423\u0434\u0430\u043b\u0438\u0442\u044c \u0431\u0438\u043b\u0435\u0442";
            this->deleteTicketButton->UseVisualStyleBackColor = true;
            this->deleteTicketButton->Click += gcnew System::EventHandler(this, &MainForm::deleteTicketButton_Click);

            // buyTicketButton
            this->buyTicketButton->Location = System::Drawing::Point(12, 347);
            this->buyTicketButton->Name = L"buyTicketButton";
            this->buyTicketButton->Size = System::Drawing::Size(120, 23);
            this->buyTicketButton->TabIndex = 1;
            this->buyTicketButton->Text = L"\u041a\u0443\u043f\u0438\u0442\u044c \u0431\u0438\u043b\u0435\u0442";
            this->buyTicketButton->UseVisualStyleBackColor = true;
            this->buyTicketButton->Click += gcnew System::EventHandler(this, &MainForm::buyTicketButton_Click);

            // refreshButton
            this->refreshButton->Location = System::Drawing::Point(660, 430);
            this->refreshButton->Name = L"refreshButton";
            this->refreshButton->Size = System::Drawing::Size(100, 23);
            this->refreshButton->TabIndex = 3;
            this->refreshButton->Text = L"\u041e\u0431\u043d\u043e\u0432\u0438\u0442\u044c";
            this->refreshButton->UseVisualStyleBackColor = true;
            this->refreshButton->Click += gcnew System::EventHandler(this, &MainForm::refreshButton_Click);

            // MainForm
            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(784, 461);
            this->Controls->Add(this->refreshButton);
            this->Controls->Add(this->tabControl);
            this->Controls->Add(this->menuStrip);
            this->MainMenuStrip = this->menuStrip;
            this->Name = L"MainForm";
            this->Text = L"\u0421\u0438\u0441\u0442\u0435\u043c\u0430 \u0443\u043f\u0440\u0430\u0432\u043b\u0435\u043d\u0438\u044f \u0430\u044d\u0440\u043e\u043f\u043e\u0440\u0442\u043e\u043c";
            this->ResumeLayout(false);
            this->PerformLayout();
        }

        void RefreshTariffsGrid()
        {
            DataTable^ dt = gcnew DataTable();
            dt->Columns->Add("Index", int::typeid);
            dt->Columns->Add("Destination", String::typeid);
            dt->Columns->Add("Class", String::typeid);
            dt->Columns->Add("Price", double::typeid);

            auto tariffs = airport->getTariffs();
            for (size_t i = 0; i < tariffs.size(); i++)
            {
                Tariff* tariff = tariffs[i];
                String^ dest = marshal_as<String^>(tariff->destination);
                String^ sClass = Utf8ToManagedString(serviceClassToString(tariff->serviceClass));
                dt->Rows->Add(static_cast<int>(i), dest, sClass, tariff->price);
            }

            tariffsDataGridView->DataSource = dt;
            tariffsDataGridView->Columns["Index"]->Visible = false;
            tariffsDataGridView->Columns["Destination"]->HeaderText = L"\u041d\u0430\u043f\u0440\u0430\u0432\u043b\u0435\u043d\u0438\u0435";
            tariffsDataGridView->Columns["Class"]->HeaderText = L"\u041a\u043b\u0430\u0441\u0441";
            tariffsDataGridView->Columns["Price"]->HeaderText = L"\u0426\u0435\u043d\u0430 (\u0440\u0443\u0431.)";
            tariffsDataGridView->Columns["Price"]->DefaultCellStyle->Format = L"F2";
        }

        void RefreshTicketsGrid()
        {
            DataTable^ dt = gcnew DataTable();
            dt->Columns->Add("Index", int::typeid);
            dt->Columns->Add("Passenger", String::typeid);
            dt->Columns->Add("Passport", String::typeid);
            dt->Columns->Add("Destination", String::typeid);
            dt->Columns->Add("Class", String::typeid);
            dt->Columns->Add("Price", double::typeid);

            auto tickets = airport->getTickets();
            for (size_t i = 0; i < tickets.size(); i++)
            {
                Ticket* ticket = tickets[i];
                String^ name = marshal_as<String^>(ticket->passengerName);
                String^ passport = marshal_as<String^>(ticket->passportData);
                String^ dest = marshal_as<String^>(ticket->tariff->destination);
                String^ sClass = Utf8ToManagedString(serviceClassToString(ticket->tariff->serviceClass));
                dt->Rows->Add(static_cast<int>(i), name, passport, dest, sClass, ticket->getPrice());
            }

            ticketsDataGridView->DataSource = dt;
            ticketsDataGridView->Columns["Index"]->Visible = false;
            ticketsDataGridView->Columns["Passenger"]->HeaderText = L"\u041f\u0430\u0441\u0441\u0430\u0436\u0438\u0440";
            ticketsDataGridView->Columns["Passport"]->HeaderText = L"\u041f\u0430\u0441\u043f\u043e\u0440\u0442";
            ticketsDataGridView->Columns["Destination"]->HeaderText = L"\u041d\u0430\u043f\u0440\u0430\u0432\u043b\u0435\u043d\u0438\u0435";
            ticketsDataGridView->Columns["Class"]->HeaderText = L"\u041a\u043b\u0430\u0441\u0441";
            ticketsDataGridView->Columns["Price"]->HeaderText = L"\u0426\u0435\u043d\u0430 (\u0440\u0443\u0431.)";
            ticketsDataGridView->Columns["Price"]->DefaultCellStyle->Format = L"F2";
        }

        void addTariffButton_Click(System::Object^ sender, System::EventArgs^ e)
        {
            TariffForm^ tariffForm = gcnew TariffForm(airport);
            if (tariffForm->ShowDialog() == System::Windows::Forms::DialogResult::OK)
            {
                RefreshTariffsGrid();
            }
        }

        void editTariffButton_Click(System::Object^ sender, System::EventArgs^ e)
        {
            if (tariffsDataGridView->CurrentRow == nullptr || tariffsDataGridView->CurrentRow->Index < 0)
            {
                MessageBox::Show(L"\u0412\u044b\u0431\u0435\u0440\u0438\u0442\u0435 \u0442\u0430\u0440\u0438\u0444 \u0434\u043b\u044f \u0440\u0435\u0434\u0430\u043a\u0442\u0438\u0440\u043e\u0432\u0430\u043d\u0438\u044f!", L"\u041e\u0448\u0438\u0431\u043a\u0430",
                    MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }
            Object^ idxObj = tariffsDataGridView->CurrentRow->Cells["Index"]->Value;
            if (idxObj == nullptr) return;
            int index = Convert::ToInt32(idxObj);
            if (index >= 0 && index < static_cast<int>(airport->getTariffsCount()))
            {
                TariffForm^ tariffForm = gcnew TariffForm(airport, static_cast<size_t>(index));
                if (tariffForm->ShowDialog() == System::Windows::Forms::DialogResult::OK)
                {
                    RefreshTariffsGrid();
                }
            }
        }

        void deleteTariffButton_Click(System::Object^ sender, System::EventArgs^ e)
        {
            if (tariffsDataGridView->CurrentRow == nullptr || tariffsDataGridView->CurrentRow->Index < 0)
            {
                MessageBox::Show(L"\u0412\u044b\u0431\u0435\u0440\u0438\u0442\u0435 \u0442\u0430\u0440\u0438\u0444 \u0434\u043b\u044f \u0443\u0434\u0430\u043b\u0435\u043d\u0438\u044f!", L"\u041e\u0448\u0438\u0431\u043a\u0430",
                    MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }
            Object^ idxObj = tariffsDataGridView->CurrentRow->Cells["Index"]->Value;
            if (idxObj == nullptr) return;
            int index = Convert::ToInt32(idxObj);
            if (index >= 0 && index < static_cast<int>(airport->getTariffsCount()))
            {
                System::Windows::Forms::DialogResult dlgResult = MessageBox::Show(L"\u0423\u0434\u0430\u043b\u0438\u0442\u044c \u0432\u044b\u0431\u0440\u0430\u043d\u043d\u044b\u0439 \u0442\u0430\u0440\u0438\u0444? \u0411\u0438\u043b\u0435\u0442\u044b \u043f\u043e \u043d\u0435\u043c\u0443 \u0442\u0430\u043a\u0436\u0435 \u0431\u0443\u0434\u0443\u0442 \u0443\u0434\u0430\u043b\u0435\u043d\u044b.",
                    L"\u041f\u043e\u0434\u0442\u0432\u0435\u0440\u0436\u0434\u0435\u043d\u0438\u0435", MessageBoxButtons::YesNo, MessageBoxIcon::Question);
                if (dlgResult == System::Windows::Forms::DialogResult::Yes)
                {
                    airport->removeTariff(static_cast<size_t>(index));
                    RefreshTariffsGrid();
                    RefreshTicketsGrid();
                }
            }
        }

        void deleteTicketButton_Click(System::Object^ sender, System::EventArgs^ e)
        {
            if (ticketsDataGridView->CurrentRow == nullptr || ticketsDataGridView->CurrentRow->Index < 0)
            {
                MessageBox::Show(L"\u0412\u044b\u0431\u0435\u0440\u0438\u0442\u0435 \u0431\u0438\u043b\u0435\u0442 \u0434\u043b\u044f \u0443\u0434\u0430\u043b\u0435\u043d\u0438\u044f!", L"\u041e\u0448\u0438\u0431\u043a\u0430",
                    MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }
            Object^ idxObj = ticketsDataGridView->CurrentRow->Cells["Index"]->Value;
            if (idxObj == nullptr) return;
            int index = Convert::ToInt32(idxObj);
            if (index >= 0 && index < static_cast<int>(airport->getTicketsCount()))
            {
                System::Windows::Forms::DialogResult dlgResult = MessageBox::Show(L"\u0423\u0434\u0430\u043b\u0438\u0442\u044c \u0432\u044b\u0431\u0440\u0430\u043d\u043d\u044b\u0439 \u0431\u0438\u043b\u0435\u0442?",
                    L"\u041f\u043e\u0434\u0442\u0432\u0435\u0440\u0436\u0434\u0435\u043d\u0438\u0435", MessageBoxButtons::YesNo, MessageBoxIcon::Question);
                if (dlgResult == System::Windows::Forms::DialogResult::Yes)
                {
                    airport->removeTicket(static_cast<size_t>(index));
                    RefreshTicketsGrid();
                }
            }
        }

        void buyTicketButton_Click(System::Object^ sender, System::EventArgs^ e)
        {
            if (airport->getTariffsCount() == 0)
            {
                MessageBox::Show(L"\u041d\u0435\u0442 \u0434\u043e\u0441\u0442\u0443\u043f\u043d\u044b\u0445 \u0442\u0430\u0440\u0438\u0444\u043e\u0432. \u0421\u043d\u0430\u0447\u0430\u043b\u0430 \u0434\u043e\u0431\u0430\u0432\u044c\u0442\u0435 \u0442\u0430\u0440\u0438\u0444\u044b.",
                    L"\u041e\u0448\u0438\u0431\u043a\u0430", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            BuyTicketForm^ buyForm = gcnew BuyTicketForm(airport);
            if (buyForm->ShowDialog() == System::Windows::Forms::DialogResult::OK)
            {
                RefreshTicketsGrid();
            }
        }

        void refreshButton_Click(System::Object^ sender, System::EventArgs^ e)
        {
            RefreshTariffsGrid();
            RefreshTicketsGrid();
        }

        void tariffsToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
        {
            tabControl->SelectedTab = tariffsTabPage;
        }

        void ticketsToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
        {
            tabControl->SelectedTab = ticketsTabPage;
        }

        void statisticsToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
        {
            PassengerInfoForm^ statsForm = gcnew PassengerInfoForm(airport);
            statsForm->ShowDialog();
        }

        void saveToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
        {
            SaveFileDialog^ saveFileDialog = gcnew SaveFileDialog();
            saveFileDialog->Title = L"\u0421\u043e\u0445\u0440\u0430\u043d\u0438\u0442\u044c \u0434\u0430\u043d\u043d\u044b\u0435";
            saveFileDialog->Filter = L"\u0422\u0435\u043a\u0441\u0442\u043e\u0432\u044b\u0435 \u0444\u0430\u0439\u043b\u044b (*.txt)|*.txt|\u0412\u0441\u0435 \u0444\u0430\u0439\u043b\u044b (*.*)|*.*";
            saveFileDialog->DefaultExt = L"txt";
            saveFileDialog->FileName = L"airport_data.txt";

            if (saveFileDialog->ShowDialog() == System::Windows::Forms::DialogResult::OK)
            {
                String^ filename = saveFileDialog->FileName;
                std::string filepath = marshal_as<std::string>(filename);

                if (airport->saveToFile(filepath))
                {
                    MessageBox::Show(L"\u0414\u0430\u043d\u043d\u044b\u0435 \u0443\u0441\u043f\u0435\u0448\u043d\u043e \u0441\u043e\u0445\u0440\u0430\u043d\u0435\u043d\u044b \u0432 \u0444\u0430\u0439\u043b:\n" + filename,
                        L"\u0421\u043e\u0445\u0440\u0430\u043d\u0435\u043d\u0438\u0435", MessageBoxButtons::OK, MessageBoxIcon::Information);
                }
                else
                {
                    MessageBox::Show(L"\u041e\u0448\u0438\u0431\u043a\u0430 \u043f\u0440\u0438 \u0441\u043e\u0445\u0440\u0430\u043d\u0435\u043d\u0438\u0438 \u0434\u0430\u043d\u043d\u044b\u0445!",
                        L"\u041e\u0448\u0438\u0431\u043a\u0430", MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
            }
        }

        void loadToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
        {
            OpenFileDialog^ openFileDialog = gcnew OpenFileDialog();
            openFileDialog->Title = L"\u0417\u0430\u0433\u0440\u0443\u0437\u0438\u0442\u044c \u0434\u0430\u043d\u043d\u044b\u0435";
            openFileDialog->Filter = L"\u0422\u0435\u043a\u0441\u0442\u043e\u0432\u044b\u0435 \u0444\u0430\u0439\u043b\u044b (*.txt)|*.txt|\u0412\u0441\u0435 \u0444\u0430\u0439\u043b\u044b (*.*)|*.*";
            openFileDialog->CheckFileExists = true;

            if (openFileDialog->ShowDialog() == System::Windows::Forms::DialogResult::OK)
            {
                String^ filename = openFileDialog->FileName;
                std::string filepath = marshal_as<std::string>(filename);

                if (airport->loadFromFile(filepath))
                {
                    MessageBox::Show(L"\u0414\u0430\u043d\u043d\u044b\u0435 \u0443\u0441\u043f\u0435\u0448\u043d\u043e \u0437\u0430\u0433\u0440\u0443\u0436\u0435\u043d\u044b \u0438\u0437 \u0444\u0430\u0439\u043b\u0430:\n" + filename,
                        L"\u0417\u0430\u0433\u0440\u0443\u0437\u043a\u0430", MessageBoxButtons::OK, MessageBoxIcon::Information);
                    RefreshTariffsGrid();
                    RefreshTicketsGrid();
                }
                else
                {
                    MessageBox::Show(L"\u041e\u0448\u0438\u0431\u043a\u0430 \u043f\u0440\u0438 \u0437\u0430\u0433\u0440\u0443\u0437\u043a\u0435 \u0434\u0430\u043d\u043d\u044b\u0445!",
                        L"\u041e\u0448\u0438\u0431\u043a\u0430", MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
            }
        }

        void exitToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
        {
            this->Close();
        }

        void ticketsDataGridView_CellDoubleClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e)
        {
            if (e->RowIndex >= 0)
            {
                String^ passport = ticketsDataGridView->Rows[e->RowIndex]->Cells["Passport"]->Value->ToString();
                PassengerInfoForm^ passengerForm = gcnew PassengerInfoForm(airport, passport);
                passengerForm->ShowDialog();
            }
        }
    };
}