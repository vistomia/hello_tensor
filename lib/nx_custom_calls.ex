defmodule NxCustomCalls do
  @moduledoc """
  Documentation for `NxCustomCalls`.
  """

  @doc """
  Hello world.

  ## Examples

      iex> NxCustomCalls.hello()
      :world

  """

  import Nx.Defn

  def setEXLA do
    Nx.default_backend(EXLA.Backend)
    Nx.Defn.default_options(compiler: EXLA)
    :ok
  end

  defn hello do
    tensor = Nx.tensor([[8, 1], [8, 1]])
    tensor2 = Nx.tensor([[1.3, 1], [1, 1]])
    tensor3 = tensor + tensor2
    tensor4 = Nx.send(tensor3)
    tensor5 = tensor3 + tensor4
    tensor6 = Nx.recv(tensor5)
    print_expr(tensor6, label: "Result Expression")
  end
end
