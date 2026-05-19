/*
  ==============================================================================

    ParamInfoManager.cpp

  ==============================================================================
*/

#include "ParamInfoManager.h"
#include "../Data/ParamInfoDatabase.h"

ParamInfoManager::ParamInfoManager() {}

ParamInfoManager::~ParamInfoManager()
{
    closePanel();
}

void ParamInfoManager::setParentForPanel(juce::Component* parent)
{
    parentForPanel = parent;
}

void ParamInfoManager::attachTo(juce::Component& target, const juce::String& paramID)
{
    target.setComponentID("P:" + paramID);
    target.addMouseListener(this, false);
}

void ParamInfoManager::attachComponentBackground(juce::Component& target, const juce::String& componentKey)
{
    target.setComponentID("C:" + componentKey);
    target.addMouseListener(this, false);
}

void ParamInfoManager::closePanel()
{
    currentPanel.reset();
}

void ParamInfoManager::mouseDown(const juce::MouseEvent& e)
{
    if (! e.mods.isPopupMenu()) return;

    auto* src = e.eventComponent;
    if (src == nullptr) return;

    const auto id = src->getComponentID();
    if (id.startsWith("P:"))
        showPanelForParam(id.substring(2), e);
    else if (id.startsWith("C:"))
        showPanelForComponent(id.substring(2), e);
}

void ParamInfoManager::showPanelForParam(const juce::String& paramID, const juce::MouseEvent& e)
{
    auto loc = ParamInfoDatabase::findParam(paramID);
    if (! loc.isValid()) return;
    // Siempre se abre con todo cerrado, sin importar de donde venga el click
    showPanelInternal(loc.componentKey, -1, e);
}

void ParamInfoManager::showPanelForComponent(const juce::String& componentKey, const juce::MouseEvent& e)
{
    showPanelInternal(componentKey, -1, e);
}

void ParamInfoManager::showPanelInternal(const juce::String& componentKey,
                                         int sectionIndex,
                                         const juce::MouseEvent& sourceEvent)
{
    if (parentForPanel == nullptr) return;

    const auto* info = ParamInfoDatabase::getComponentInfo(componentKey);
    if (info == nullptr) return;

    currentPanel = std::make_unique<ParamInfoPanel>();
    currentPanel->onClose = [this] { closePanel(); };
    parentForPanel->addAndMakeVisible(*currentPanel);

    // Panel mas ancho para que el contenido respire
    const int panelW    = 480;
    const int panelMaxH = parentForPanel->getHeight() - 20;

    auto sourceGlobal   = sourceEvent.eventComponent->getScreenBounds();
    auto parentGlobal   = parentForPanel->getScreenBounds();
    auto sourceInParent = sourceGlobal.translated(-parentGlobal.getX(), -parentGlobal.getY());

    int x = sourceInParent.getRight() + 8;
    int y = sourceInParent.getY();

    if (x + panelW > parentForPanel->getWidth())
        x = sourceInParent.getX() - panelW - 8;
    if (x < 4) x = 4;
    if (y < 4) y = 4;

    currentPanel->setBounds(x, y, panelW, panelMaxH);
    currentPanel->setInfo(*info, sectionIndex);

    int desiredH = juce::jlimit(180, panelMaxH, currentPanel->getDesiredHeight());
    if (y + desiredH > parentForPanel->getHeight() - 4)
        y = juce::jmax(4, parentForPanel->getHeight() - desiredH - 4);

    currentPanel->setBounds(x, y, panelW, desiredH);
    currentPanel->toFront(true);
}
