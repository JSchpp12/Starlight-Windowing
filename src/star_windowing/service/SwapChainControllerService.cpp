#include "star_windowing/service/SwapChainControllerService.hpp"

#include <star_common/HandleTypeRegistry.hpp>
#include <starlight/core/Exceptions.hpp>

#include <cassert>

namespace star::windowing
{

SwapChainControllerService::SwapChainControllerService(SwapChainControllerService &&other)
    : ListenForRequestForSwapChainPolicy<SwapChainControllerService>{*this},
      m_frameTracker{other.m_frameTracker}, m_swapChain{std::move(other.m_swapChain)}, m_listenerHandle{},
      m_listenFrameComplete{*this}, m_listenPrepNextFrame{*this}, m_winContext{std::move(other.m_winContext)},
      m_eventBus{std::move(other.m_eventBus)}, m_device{std::move(other.m_device)}
{
    other.m_frameTracker = nullptr;

    if (m_eventBus != nullptr)
    {
        other.cleanup(*m_eventBus);
        initListeners(*m_eventBus);
    }
}

SwapChainControllerService &SwapChainControllerService::operator=(SwapChainControllerService &&other)
{
    if (this != &other)
    {
        m_frameTracker = other.m_frameTracker;
        m_swapChain = std::move(other.m_swapChain);
        m_winContext = std::move(other.m_winContext);
        m_eventBus = std::move(other.m_eventBus);
        m_device = std::move(other.m_device);
        other.m_frameTracker = nullptr;

        if (m_eventBus != nullptr)
        {
            other.cleanup(*m_eventBus);
            initListeners(*m_eventBus);
        }
    }

    return *this;
}

void SwapChainControllerService::cleanup(common::EventBus &eventBus)
{
    cleanupListeners(eventBus);
}

void SwapChainControllerService::setInitParameters(star::service::InitParameters &params)
{
    m_eventBus = &params.eventBus;
    m_device = &params.device;
    m_frameTracker = &params.frameTracker;
}

void SwapChainControllerService::onStartOfNextFrame(const star::event::StartOfNextFrame &event, bool &keepAlive)
{
    assert(m_frameTracker != nullptr && "SwapChainControllerService requires the DeviceContext frame tracker");

    m_frameTracker->getCurrent().setFinalTargetImageIndex(incrementNextSwapChainImage(*m_frameTracker));

    keepAlive = true;
}

void SwapChainControllerService::init()
{
    assert(m_eventBus != nullptr);
    assert(m_frameTracker != nullptr && "SwapChainControllerService requires the DeviceContext frame tracker");

    m_swapChain = SwapChain(m_winContext);
    m_swapChain.prepRender(*m_device, *m_eventBus, *m_frameTracker);
    initListeners(*m_eventBus);
}

void SwapChainControllerService::initListeners(common::EventBus &eventBus)
{
    ListenForRequestForSwapChainPolicy<SwapChainControllerService>::init(eventBus);
    m_listenFrameComplete.init(eventBus);
    m_listenPrepNextFrame.init(eventBus);
}

void SwapChainControllerService::cleanupListeners(common::EventBus &eventBus)
{
    ListenForRequestForSwapChainPolicy<SwapChainControllerService>::cleanup(eventBus);
    m_listenFrameComplete.cleanup(eventBus);
    m_listenPrepNextFrame.cleanup(eventBus);
}

void SwapChainControllerService::shutdown()
{
    // delete the swapchain
    assert(m_device != nullptr);

    m_swapChain.cleanupRender(*m_device);
}

void SwapChainControllerService::onFrameComplete(const star::event::FrameComplete &event, bool &keepAlive)
{
    assert(m_frameTracker != nullptr && "SwapChainControllerService requires the DeviceContext frame tracker");

    m_frameTracker->triggerIncrementForCurrentFrame();

    m_frameTracker->getCurrent().setFrameInFlightIndex(incrementNextFrameInFlight(*m_frameTracker));

    keepAlive = true;
}

uint8_t SwapChainControllerService::incrementNextSwapChainImage(const common::FrameTracker &frameTracker)
{
    const auto aResult = m_swapChain.acquireNextSwapChainImage(*m_device, frameTracker);

    if (aResult.result == vk::Result::eErrorOutOfDateKHR)
    {
        STAR_THROW("Swapchain is out of date and support for recreation is not implemented");
    }
    else if (aResult.result != vk::Result::eSuccess && aResult.result != vk::Result::eSuboptimalKHR)
    {
        STAR_THROW("Failed to acquire swapchain image due to suboptimal khr layout");
    }

    return static_cast<uint8_t>(aResult.value);
}

uint8_t SwapChainControllerService::incrementNextFrameInFlight(const common::FrameTracker &frameTracker) const noexcept
{
    const uint8_t &max = frameTracker.getSetup().getNumFramesInFlight();
    const uint8_t &current = frameTracker.getCurrent().getFrameInFlightIndex();

    return (current + 1) % max;
}

} // namespace star::windowing