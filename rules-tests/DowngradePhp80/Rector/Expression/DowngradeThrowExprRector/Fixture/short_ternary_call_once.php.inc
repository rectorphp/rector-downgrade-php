<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeThrowExprRector\Fixture;

class ShortTernaryCallOnce
{
    public function run()
    {
        $id = $this->resolveId() ?: throw new \RuntimeException();

        return $id;
    }

    public function go()
    {
        return $this->resolveId() ?: throw new \RuntimeException();
    }

    private function resolveId()
    {
        return random_int(0, 1);
    }
}

?>
-----
<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeThrowExprRector\Fixture;

class ShortTernaryCallOnce
{
    public function run()
    {
        $id = $this->resolveId();
        if (!$id) {
            throw new \RuntimeException();
        }
        return $id;
    }

    public function go()
    {
        $result = $this->resolveId();
        if (!$result) {
            throw new \RuntimeException();
        }
        return $result;
    }

    private function resolveId()
    {
        return random_int(0, 1);
    }
}

?>
